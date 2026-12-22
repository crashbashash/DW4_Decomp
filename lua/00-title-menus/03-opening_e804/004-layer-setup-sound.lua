-- start.lua
-- Runs when the files of the opening movie stage are loaded: does the usual layer setup with controller input off,
-- then stops the background music, ambient sounds and sound effects.
funcStartLayerSet()
be:sd("SOUND", nil, -1, "BGMSTOP")
be:sd("SOUND", nil, -1, "ENVSTOP")
be:sd("SOUND", nil, -1, "SESTOP")
