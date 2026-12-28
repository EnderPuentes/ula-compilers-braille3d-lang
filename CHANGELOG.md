# Changelog

## [1.1.0](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/compare/v1.0.2...v1.1.0) (2026-12-28)


### Features

* **cli:** print the parse tree and label each kind of error ([7f840b8](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/7f840b8a427b34f1143e6c8efc92fa49c532be5e))
* **lexer:** report the line and column of lexical errors ([5b3d15e](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/5b3d15ee0f83a87beb3105f5ce58c549f67a438e))
* **parser:** add the LL(1) parser and its parse tree ([fb3860b](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/fb3860b4dfa7c84a19833b52f4a1ebe9968592d6))
* **parser:** add the LL(1) parser with parse tree and error positions ([182a6e2](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/182a6e29df452758771497a0bf07e6fa57c60882))


### Documentation

* describe the parser phase ([547829c](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/547829c0f7957ffee6abd41f45b52b03b346c388))
* fix the DeSiGNAR checkout and update the make test description ([bd62888](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/bd62888108e0cfd7a2076ce06e4cf3ac8a5eee02))


### Miscellaneous Chores

* merge develop into main ([2dd7fd6](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/2dd7fd693e323def83cf76946fe6a6c62db6e492))
* sync main into develop ([8fef798](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/8fef7985f4d56eb52c8b44549c120cc0bbc7e9c4))

## [1.0.2](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/compare/v1.0.1...v1.0.2) (2026-11-17)


### Bug Fixes

* **lexer:** accept everyday symbols in comments ([500286e](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/500286e47a7d4b0ffed98fbece6bec4e011b6f49))
* **lexer:** accept everyday symbols in comments ([7daa34b](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/7daa34bd20f94adf4056baa8ef95a7881df3980b))


### Documentation

* state that the braille scope is place signage ([12885e1](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/12885e1df974ddd818748460ed258b87c24fc751))


### Build System

* compile with -O2 to cut the lexer startup time ([5e3b3f2](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/5e3b3f2835845d842612e0e51e9988b0c0a985f6))
* compile with -O2 to cut the lexer startup time ([6df6989](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/6df6989ad80011adb8ab90d6f2faf0caf77dd908))


### Miscellaneous Chores

* merge develop into main ([c8eb094](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/c8eb094af81976dcb6b06ff6993fe20cfb67c732))
* sync main into develop ([9455d79](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/9455d790ac618abe8a6a91f9311e0e1480346e95))

## [1.0.1](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/compare/v1.0.0...v1.0.1) (2026-11-17)


### Reverts

* **release:** remove the initial version setting ([5ab080f](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/5ab080fc50aef7ed746932075296e2efca95b7ff))


### Documentation

* **releasing:** state that the release waits for its pull request and update the versions ([440504e](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/440504ea1db2ae376601889512fae278c3793e7c))


### Miscellaneous Chores

* release the documentation fixes as v1.0.1 ([885bbce](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/885bbcec08440f8f70ff06ea30424ee73bf647e5))
* sync main into develop ([bff284d](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/bff284d222bb5a1be8bb586d508463ebdf180943))

## 1.0.0 (2026-11-17)


### Features

* add program skeleton with version header ([896592f](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/896592f4cec0f361c34ee51682f1e0128583abf0))
* **examples:** add a sign with PETG and accented strings ([7412336](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/7412336b2389b3a7d729bc90988ca8a483415d2f))
* **lexer:** implement the braille3d lexer ([877cf99](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/877cf99f232b6121728eae465acd264ac9f074be))
* **lexer:** implement the lexer for Braille3D language ([0f62a17](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/0f62a170ac08b3ce4602d0aafbf5bfd5f60c4acb))
* **lexer:** make CONTENT a reserved word ([b62c195](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/b62c1958cafd4a866bda6c32ce17c42c5b72b874))


### Bug Fixes

* ignore make targets that have no real recipe in pre-push ([4626af4](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/4626af452c535557acb32635ce6f6a64f4a53240))
* **lexer:** recognize real whitespace characters in WS ([0454aca](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/0454aca6988997437b0dbf538212dab07111e6ab))


### Code Refactoring

* **examples:** use English names and comments ([5e8aed1](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/5e8aed17609b130b62e6fc0f1c223c28a3671542))
* **lexer:** translate comments and messages to English ([8186aef](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/8186aef748792626947ef14d63675a0ff6d0e64f))
* move the lexer, docs and examples to the project layout ([217efa5](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/217efa539665ea25c862843852725a72daecc701))
* use the Braille3D namespace in every header ([a281f8a](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/a281f8a4ae9211b66a9549147011914e20b0427d))


### Documentation

* add architecture overview ([e7f4208](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/e7f4208d821b58b2cef76aad94696e796b27ebf7))
* add contributing guide ([0896e71](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/0896e719fe505ebe1e9d565cc8378f1aee8d0cc8))
* add getting started guide ([77f906c](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/77f906cdecc864d969f85a905b244fdf205edd2a))
* add license, lexer documentation and example files ([053ccdd](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/053ccdd124cd4decb45aa082924b191e46ecfa19))
* add README with prerequisites and setup steps ([a659e8c](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/a659e8c16579ed8d933be3c04ddba5007beadd07))
* describe project layout and make targets in README ([abb0007](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/abb0007665d79293ff4fbce96dcf6f3e8cdaed42))
* describe the release process ([2d915a9](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/2d915a9eeba8e63540e67229176ddcfcfba6930c))
* document git hooks and branch policy ([8c94f85](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/8c94f85edc62437d3313c80e33158615be113bb2))
* **examples:** update the syntax guide ([83c108d](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/83c108d9bc79724642056be3d4f2e00c074d372e))
* expand the license with the academic terms ([35279d9](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/35279d9f98cb59050a4fb3a8f6f4fa04bef4f97f))
* **lexer:** adapt the lexer and syntax guides to the new layout ([e77a058](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/e77a05809de30195fef81d00a8711994ccc1acc9))
* **lexer:** add blank lines to the lexer guide ([dd9cf60](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/dd9cf604b26f4b4adb3aeebec26529e03f8a047b))
* **lexer:** bold the regex column of the base table ([cc702ec](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/cc702ec78a60e6c2159607c2065c695c0371982b))
* **lexer:** document the escape rule of DeSiGNAR and the WS pattern ([16ebe28](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/16ebe28ebfb544e19a0b8b343b0f21d736c0fcf0))
* **lexer:** fix the spacing of the WS table row ([2e5b887](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/2e5b887f59a3ccd1dc445a18e91d20a8cc8fc0be))
* **lexer:** format the regex column of the base table ([dafd2b0](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/dafd2b045ec1a684173beaec8d6b75aece05e0ec))
* **lexer:** quote the regex column of the base table ([50b6677](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/50b6677a5b10d52e3da374edbd3f973627ae92ff))
* **lexer:** renumber sections and headings ([323f944](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/323f944815d090b2a9432777115a958a7e3fe3dd))
* **lexer:** renumber the clean flow section ([879d13e](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/879d13ef0fac155403f1a8cdfc0ca7596cc2b266))
* **lexer:** state the string character set as lexical design ([0d9aa1c](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/0d9aa1c0816530e88000b41acfb4b1286f787907))
* link the contributing and getting started guides from the README ([c998c22](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/c998c221359d1b92c331d6256e78f070a97fd917))
* **readme:** add the delivery phases section ([02b4825](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/02b482513f1a62fc2c9f0592540f30f7139511bf))
* support g++ as the only compiler ([d440c10](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/d440c104c35ec2d10606a1c96c55d1f48bba0d50))
* update the release process with the new config, token and sync ([0def6e2](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/0def6e238c73c79f280c5e57c667a7471aedc16f))
* write the project documentation in Spanish ([e2f95eb](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/e2f95eb93d8e26f82403838f3d2caf0808e4b0fb))


### Build System

* add build, lint and format targets ([1bee7b9](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/1bee7b9c93ba7d0faae280efdae4dfa3470e8f47))
* add commit-msg hook for Conventional Commits in English ([e0ea9e3](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/e0ea9e318b082d96b9ef3f8c648867971299848d))
* add config file with DeSiGNAR path and compiler options ([048a0ab](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/048a0ab1235c289521ab9180d572b74cf367104f))
* add Makefile with dependency checks and test discovery ([94a6e1f](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/94a6e1f807250a7e46865dc0874f5a9af36d87c1))
* add pre-commit hook for secrets and clang-format ([52297a5](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/52297a58f69c290538017f1c0541988b9b775425))
* add pre-push hook running make build, lint and test ([7967199](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/7967199b385f86b34116d1564c2a9ebca6532df2))
* compile every source found under src ([9ed672b](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/9ed672b5e74807a2f2e8a7cd9c50acb96598d3b7))
* mark the version line for release-please ([9bd1674](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/9bd167486729cb9e3a98495ca7ece9963a89c143))
* restrict branches to issue branches cut from develop ([40b63ce](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/40b63ce1d009e5f120ac81db458c0eb17e795e47))
* start the version at 0.0.0 before the first release ([4e3d640](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/4e3d640fd7c97eef9129cbeea2c9331c41bf190c))


### Styles

* adopt the DeSiGNAR clang-format style ([c0ecebf](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/c0ecebf5ea15bd4d5c7d7cb869b3a9188af11189))


### Miscellaneous Chores

* add clang-format configuration ([bde3840](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/bde3840fdce7866052924e3918860972536a143e))
* initial commit ([4b1d325](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/4b1d3251eaef3d0a78b831f5383578a32e93fdd5))
* release the lexer phase as v0.1.0 ([2f1810d](https://github.com/EnderPuentes/ula-compilers-braille3d-lang/commit/2f1810db0555637cd63b5f1fa9b14ff155076a00))
