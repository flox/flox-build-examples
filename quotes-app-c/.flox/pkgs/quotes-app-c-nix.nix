{ stdenv, lib }:

stdenv.mkDerivation {
  pname = "quotes-app-c";
  version = "0.0.1";

  src = ../../.;

  installFlags = [
    "PREFIX=$(out)"
    "SUFFIX=-nix"
  ];

  meta = with lib; {
    description = "Quotes app written in C with a shared library";
  };
}
