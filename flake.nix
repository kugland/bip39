{
  description = "Development environment for bip39";
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  inputs.flake-parts.url = "github:hercules-ci/flake-parts";
  inputs.flake-compat.url = "https://flakehub.com/f/edolstra/flake-compat/1.tar.gz";

  outputs = inputs @ {flake-parts, ...}:
    flake-parts.lib.mkFlake {inherit inputs;} {
      systems = [
        "i686-linux"
        "x86_64-linux"
        "aarch64-linux"
        "x86_64-darwin"
        "aarch64-darwin"
      ];
      perSystem = {
        pkgs,
        lib,
        config,
        system,
        ...
      }: {
        packages =
          {
            bip39 = pkgs.callPackage ./package.nix {};
            default = config.packages.bip39;
          }
          # Fully static and linked against musl: the release binaries.
          # Stripped of all symbols, not just debug info (the default).
          # Tests `system` rather than pkgs, so listing the packages doesn't
          # import nixpkgs, which throws on x86_64-darwin.
          // lib.optionalAttrs (lib.hasSuffix "-linux" system) {
            bip39-static = (pkgs.pkgsStatic.callPackage ./package.nix {}).overrideAttrs {
              stripAllList = ["bin"];
            };
          };
        apps = {
          bip39 = {
            type = "app";
            program = "${config.packages.bip39}/bin/bip39";
          };
          default = config.apps.bip39;
        };
        # mkShell (not numtide/devshell) so that the stdenv setup hooks run and
        # pkg-config can find libsodium and CUnit for meson
        devShells.default = pkgs.mkShell {
          inputsFrom = [config.packages.bip39];
          packages = with pkgs; [
            # Second compiler, for building with clang as well as gcc
            clang
            # clang-format (and clangd)
            clang-tools
            # For mkwordlists.pl
            perl
            # Nix formatter
            alejandra
          ];
        };
        # Statically linked toolchain and libraries (musl on Linux):
        #   nix develop .#static -c meson setup build-static
        devShells.static = pkgs.pkgsStatic.mkShell {
          inputsFrom = [(pkgs.pkgsStatic.callPackage ./package.nix {})];
        };
      };
    };
}
