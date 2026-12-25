# AGENTS.md — ForeverCore

The game server for the **WoW Forever client (Classic 1.60.1)**: `worldserver` and `bnetserver`, based on TrinityCore.
This repository started as an import of [Karrz1/ForeverCore](https://github.com/Karrz1/ForeverCore)'s `forever` at
0.1.44 (`UPSTREAM`), without its history (TrinityCore's has commits GitHub refuses outside a fork) and without
`sql/old`. It is not a fork on GitHub, so nothing links it to upstream but `UPSTREAM`.

## The other repositories

| Repository | What it is | How it meets this one |
|---|---|---|
| [ForeverBots](https://github.com/ForeverCoreProject/ForeverBots) | The PlayerbotV2 bots module, its migrations and tests | Cloned at `src/modules/PlayerbotV2`; `BUILD_PLAYERBOT_V2=1` / the image's `BOTS=1` |
| [ForeverBnetServer](https://github.com/ForeverCoreProject/ForeverBnetServer) | The login server (`bnetserver`) | Cloned at `src/server/bnetserver`; `docker/components.env` pins the commit the images build |
| [BotBridge](https://github.com/ForeverCoreProject/BotBridge) | The bots' language-model chat program | Its own image; `docker/components.env` pins the commit a release ships beside the server |
| ForeverBotsAddon, ForeverBotsPanel, ForeverGMPanel, … | The in-game add-ons | Their own releases; nothing of them is in the server or its image |
| [ForeverLauncher](https://github.com/ForeverCoreProject/ForeverLauncher) | The launcher and the sign-up website | Talks to bnetserver's launcher REST and the worldserver's SOAP |
| [ForeverDeploy](https://github.com/ForeverCoreProject/ForeverDeploy) | Runs the images on Kubernetes | Pins a release's image tags |

A change that crosses a line in that table is a change to both repositories: say so in both pull requests.

## Taking an upstream release

Upstream shares no history with this repository, so a sync is upstream's diff since `UPSTREAM`'s `REF`, applied on a
branch from `main`. Upstream's `src/modules/PlayerbotV2` lives on its `forever-bots` branch and goes to ForeverBots,
never here.

```sh
git remote add karrz1 https://github.com/Karrz1/ForeverCore.git    # once; fetch only
git remote set-url --push karrz1 DISABLED
git -c fetch.fsckObjects=false fetch karrz1 forever --no-tags       # TrinityCore's history has a malformed author line
git worktree add ../ForeverCore-sync-<version> -b sync-<version> origin/main
cd ../ForeverCore-sync-<version>
git diff "$(sed -n 's/^REF=//p' UPSTREAM)" karrz1/forever -- . ':!sql/old' | git apply -3 --index
# resolve, set REF in UPSTREAM to karrz1/forever, commit, push
gh pr create --repo ForeverCoreProject/ForeverCore --title "feat(sync): Karrz1/ForeverCore <version>"
```

- **In a conflict, upstream's version wins** for anything upstream has shipped. Keep ours only for what is ours.
- If upstream took one of our changes, its version replaces ours; delete our copy of an SQL update it shipped under
  another name rather than keeping both.
- Releases are release candidates, `vX.Y.Z-rc.N` (`release.yml`), and PTR runs them. Live never runs an rc: once PTR
  has run one, **Promote to live** (`promote.yml`, by hand) tags its images `vX.Y.Z` without rebuilding them,
  publishes the final release, and opens the pull request that moves the manifest to `X.Y.Z`. Merge that pull request
  before the next release pull request. To start a line by hand, use a `Release-As: X.Y.Z-rc.1` footer.

## Changes

Ordinary pull requests into `main`, squash-merged, with a Conventional Commit title (`feat(realmlist): …`,
`fix(build): …`; `pr-title.yml` checks it). The title is what release-please puts in the changelog. A fix upstream
would take too can also go to Karrz1/ForeverCore as a pull request following its `CONTRIBUTING.md`.

## SQL update files and hotfix_data Ids

Updates are `sql/custom/<db>/YYYY_MM_DD_NN_<db>_<name>.sql`, and upstream uses sequence numbers up to the 80s within
a single day. Two files with the same name hide each other in the DB updater, so **an update of ours puts `tfc` where
upstream puts `forever`** (`2026_12_22_00_hotfixes_tfc_<topic>.sql`); upstream's names never contain it, so a sync
cannot bring in a file of the same name. A `hotfix_data` Id block is the next unused one:
`git grep -E 'block 21[0-9]{5}' -- sql/custom/hotfixes` first, and record the block in the file's header comment.

Never rename an update that has been applied anywhere: the updater tracks applied files by name, so a renamed file runs
a second time.

## Builds and images

- The Ubuntu, macOS and Windows workflows build every pull request with warnings as errors. **Push and let them
  build**; do not build the whole tree locally.
- One image is built at release (`images.yml`): `ghcr.io/forevercoreproject/forever-worldserver`, the world server
  with the bots, which ForeverDeploy runs. The login server (`forever-bnetserver`) and the bot bridge
  (`forever-bot-bridge`) are images of their own, released by ForeverBnetServer and BotBridge on their own versions.
  `docker/README.md` has the image and compose setup; `docker buildx build --check -f docker/Dockerfile .` checks
  the Dockerfile in seconds.
- `bash docker/tests/entrypoint_test.sh` checks the entrypoint without a database (with ForeverBots cloned in, also
  the bots' schema import).
- **A pull request labelled `ltr`** also gets an image (`pr-images.yml`): `forever-worldserver:pr-<n>-<sha7>`, rebuilt
  on each push while the label is on, to try it on ForeverDeploy's LTR (`make local-up KC_PROJECT=ltr
  LOCAL_SERVER_TAG=<tag>`) before it is merged. It is never released or promoted. Forks' pull requests are not built.
  Every push to `main` is built too (`main-<sha7>`, `main`), which keeps the compiler cache warm: image builds carry
  ccache between runs (`images.yml`), so a pull request's build recompiles only what it changed.
