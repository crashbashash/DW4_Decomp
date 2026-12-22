# `testing/`

Tests that need no emulator, and [notes on looking at the running game](tools.md). The compiler's and the build's own tests are in `tools/`.

```sh
for t in testing/test_*.py; do python3 "$t" || break; done
python3 -m unittest discover -s tools -p 'test_*.py'
```

Your own copy of the game's data belongs into `../local/`, outside the repository; the scripts look for `../local/extracted/NDMW.AFS`.
