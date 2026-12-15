# Checking the seven-triangle bound

Run the following command from the high-triangles directory with Python 3.

    python supplement_build.py verify

This checks the ZIP, its exact member list and the companion files against the manifest. It neither executes the mathematical checkers nor extracts any files.

For the mathematics, follow the [proof dependencies](supplement.md#s6-proof-dependencies). Match the archive paths to the manifest. The source inventory records research inputs, including references outside the package. The manifest defines what is included.

Inspect each checker's required inputs and output paths first. Use a fresh working copy for each check and preserve the recorded results. Some programs require Node, PowerShell, Lean with mathlib, or a C++ compiler. Some refer to machine-specific paths. Document any path changes and compare mathematical results separately from timing data. Keep the input hashes and verification rules intact.

## Scope of reproduction

A separate bounded P8 check was previously run in a fresh local directory
with the exact archived checker (SHA256
fe5a4a5da70a966cd2136a4d4059fb76ebd148d0c53ec145dad3511a6aa8309b),
using Node v24.14.1: 1161 candidates, 150 propagated boundaries, zero survivors.
Its mathematical records matched the retained evidence. This was one check,
not a replay of the full seven-triangle proof. No mathematical checker is executed by
the public byte verifier or by the archive packaging process.

P8 retains executable-audit evidence rather than a standalone derivation DAG;
S2 retains its independent-implementation qualification; C2 only establishes
its completed prefix, with C3 completing the remaining cases. No external human peer review or formal verification of the whole theorem is claimed.
