# Changelog

## [0.1.47-rc.4](https://github.com/ForeverCoreProject/ForeverCore/compare/v0.1.47-rc.3...v0.1.47-rc.4) (2026-12-26)


### Fixed

* **docker:** the login server no longer rewrites its realm's address ([#30](https://github.com/ForeverCoreProject/ForeverCore/issues/30)) ([9f69ed2](https://github.com/ForeverCoreProject/ForeverCore/commit/9f69ed25ef6f05a236a6f7a52fc4f3ee66d4c012))

## [0.1.47-rc.3](https://github.com/ForeverCoreProject/ForeverCore/compare/v0.1.47-rc.2...v0.1.47-rc.3) (2026-12-25)


### Added

* **images:** publish the world server as forever-worldserver alone ([#28](https://github.com/ForeverCoreProject/ForeverCore/issues/28)) ([69bbd80](https://github.com/ForeverCoreProject/ForeverCore/commit/69bbd8053f597cdcf4a5b4021fbd78d8850324c8))

## [0.1.47-rc.2](https://github.com/ForeverCoreProject/ForeverCore/compare/v0.1.47-rc.1...v0.1.47-rc.2) (2026-12-25)


### Added

* **pdump:** export and import a character through SOAP ([#15](https://github.com/ForeverCoreProject/ForeverCore/issues/15)) ([4968356](https://github.com/ForeverCoreProject/ForeverCore/commit/496835608c5d68e3e3b6afdf10f57e1773dab012))


### Fixed

* **movement:** keep a feared player on the floor, with or without a navmesh ([#14](https://github.com/ForeverCoreProject/ForeverCore/issues/14)) ([2e8b709](https://github.com/ForeverCoreProject/ForeverCore/commit/2e8b70994510c5c4b1c4b6a8b33ef297812f5036))

## [0.1.47-rc.1](https://github.com/ForeverCoreProject/ForeverCore/compare/v0.1.46...v0.1.47-rc.1) (2026-12-25)


### Added

* **sync:** Karrz1/ForeverCore forever at 54d0dfb (Vanilla Permafrost and Cone of Cold options) ([#24](https://github.com/ForeverCoreProject/ForeverCore/issues/24)) ([afd5718](https://github.com/ForeverCoreProject/ForeverCore/commit/afd57181ce2d40b76d778983ec1173bfb26f7d5b))


### Fixed

* **barrow:** stop fungal trash healing 20% a second from Curative Spores ([#25](https://github.com/ForeverCoreProject/ForeverCore/issues/25)) ([ea6ff31](https://github.com/ForeverCoreProject/ForeverCore/commit/ea6ff31a910dd7281549c13234a9f276fffdaef8))

## [0.1.46](https://github.com/ForeverCoreProject/ForeverCore/compare/v0.1.45...v0.1.46) (2026-12-24)


### Added

* **sync:** Karrz1/ForeverCore forever at 719197e (healthstone charges, Southshore raid) ([#21](https://github.com/ForeverCoreProject/ForeverCore/issues/21)) ([14d6a27](https://github.com/ForeverCoreProject/ForeverCore/commit/14d6a27396cc92e82d2c8f14bd7d9863920211cc))

## [0.1.45](https://github.com/ForeverCoreProject/ForeverCore/compare/v0.1.44-rc.7...v0.1.45) (2026-12-23)


### Added

* **bots:** carry the bot fixes from blairham/ForeverCore (ForeverBots[#2](https://github.com/ForeverCoreProject/ForeverCore/issues/2)) ([#17](https://github.com/ForeverCoreProject/ForeverCore/issues/17)) ([625eb99](https://github.com/ForeverCoreProject/ForeverCore/commit/625eb992b5d64083a97a2875a245dfa92e86a3e1))
* **docker:** images and releases built from the split repositories ([#10](https://github.com/ForeverCoreProject/ForeverCore/issues/10)) ([f44e8b0](https://github.com/ForeverCoreProject/ForeverCore/commit/f44e8b0013c56cb7c4dc3c12cdd68ed974d32318))
* the server fixes from blairham/ForeverCore ([#4](https://github.com/ForeverCoreProject/ForeverCore/issues/4)) ([91ac3dc](https://github.com/ForeverCoreProject/ForeverCore/commit/91ac3dc469d32098088e9aebc00874485de25eb8))


### Fixed

* **bots:** pin ForeverBots past the session-api change ([#19](https://github.com/ForeverCoreProject/ForeverCore/issues/19)) ([b1c5009](https://github.com/ForeverCoreProject/ForeverCore/commit/b1c5009c8243dabf5d0b9d1d61ec89d948f6c658))
* **ci,build:** Windows finds MySQL on PATH, and pet spirit regen builds with warnings as errors ([#3](https://github.com/ForeverCoreProject/ForeverCore/issues/3)) ([7132bd1](https://github.com/ForeverCoreProject/ForeverCore/commit/7132bd1becbfa2da8a66e252008b6e6d193143f5))


### CI

* **release:** plain versions from 0.1.45, released by the App, images on GHCR only ([#11](https://github.com/ForeverCoreProject/ForeverCore/issues/11)) ([049ba59](https://github.com/ForeverCoreProject/ForeverCore/commit/049ba59bb2efb9049d3361ddecd710e79d40f1ba))
