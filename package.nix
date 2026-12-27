{
  pkgs ? import <nixpkgs> {},
  lib ? pkgs.lib,
  stdenv ? pkgs.stdenv,
  meson ? pkgs.meson,
  ninja ? pkgs.ninja,
  pkg-config ? pkgs.pkg-config,
  libsodium ? pkgs.libsodium,
  utf8proc ? pkgs.utf8proc,
  cunit ? pkgs.cunit,
}:
stdenv.mkDerivation {
  pname = "bip39";
  # Single source of truth for the version: the project() call in meson.build
  version = let
    lines = lib.splitString "\n" (builtins.readFile ./meson.build);
    matches = map (builtins.match "[[:space:]]*version[[:space:]]*:[[:space:]]*'([^']+)'.*") lines;
  in
    builtins.head (lib.findFirst (m: m != null) (throw "version not found in meson.build") matches);
  src = lib.fileset.toSource {
    root = ./.;
    fileset = lib.fileset.unions [./meson.build ./src ./tests];
  };
  nativeBuildInputs = [meson ninja pkg-config];
  # CUnit is needed at configure time: meson.build always declares the tests
  buildInputs = [libsodium cunit utf8proc];
  doCheck = true;
  meta = with lib; {
    description = "Command-line tool to generate and check BIP-0039 mnemonic phrases";
    homepage = "https://github.com/kugland/bip39";
    license = licenses.mit;
    maintainers = [maintainers.kugland];
    platforms = platforms.unix;
    mainProgram = "bip39";
  };
}
