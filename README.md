# bip39

[![Release](https://img.shields.io/github/v/release/kugland/bip39)](https://github.com/kugland/bip39/releases/latest)
[![GitHub Actions Workflow Status](https://img.shields.io/github/actions/workflow/status/kugland/bip39/.github%2Fworkflows%2Fci.yml)](https://github.com/kugland/bip39/actions/workflows/ci.yml)
[![License](https://img.shields.io/github/license/kugland/bip39)](./LICENSE)

A command-line tool to generate BIP-0039[^BIP0039] mnemonic phrases.

[^BIP0039]: BIP-0039 is a proposed standard for generating mnemonic phrases from
a random number to create deterministic keys for wallets. *The standard was
never approved though, so its use is **not** recommended for new wallets*, even
though many wallets still support it. [BIP-0039: “Mnemonic code for generating
deterministic keys”, M. Palatinus, P. Rusnak, A. Voisine, and S. Bowe](
https://github.com/bitcoin/bips/blob/master/bip-0039.mediawiki).

## Usage

`bip39 [OPTIONS]`

### Options

  * **-b** <var>BITS</var>:
    Number of bits in the mnemonic code.

    Valid values are **128**, **160**, **192**, **224**, and **256**.

  * **-l** <var>LANG</var>:
    Language of the mnemonic words.

    Valid values are **cs** (Czech), **en** (English), **es** (Spanish), **fr**
    (French), **it** (Italian), **ja** (Japanese), **ko** (Korean), **pt**
    (Portuguese), **zh_cn** (Simplified Chinese), and **zh_tw** (Traditional
    Chinese).

  * **-n**:
    Add a number to each word in the mnemonic phrase.

  * **-h**:
    Show help message and exit.

  * **-V**:
    Show version information and exit.

## Installation

### On Arch Linux

On Arch Linux, you can install [`bip39-git`](https://aur.archlinux.org/packages/bip39-git)
from the AUR.

### On NixOS

On NixOS, this project is available from the [NUR](https://github.com/nix-community/NUR):

```nix
{config}: {
    environment.systemPackages = [config.nur.repos.kugland.bip39];
}
```

### On Other Systems

On other systems, you can build and install the project using [Meson](https://mesonbuild.com/)
and [Ninja](https://github.com/ninja-build/ninja). After cloning the repository, and installing
the dependencies, run the following commands:

```bash
meson setup build
meson compile -C build
meson install -C build
```

### Dependencies

* [libsodium](https://libsodium.org/)
* [utf8proc](https://juliastrings.github.io/utf8proc/)
* [CUnit](https://cunit.sourceforge.net/) (for tests)

## Development

With [Nix](https://nixos.org/), `nix develop` (or `nix-shell`) opens a shell
with all the dependencies, gcc and clang, and `clang-format`. Then `make` builds
the project and runs the tests, and `make format` formats the sources.

CI checks formatting, builds with gcc and clang with strict warnings treated as
errors, and runs the tests under AddressSanitizer and UndefinedBehaviorSanitizer
(see [`.github/workflows/ci.yml`](.github/workflows/ci.yml)).

## Copyright & License

This project was written by André Kugland, and is released under the MIT
License — see the [LICENSE](LICENSE) file for details.
