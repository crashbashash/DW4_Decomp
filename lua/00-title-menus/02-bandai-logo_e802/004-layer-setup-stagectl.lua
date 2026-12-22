-- first.lua
-- Runs when the stage begins: takes the loading picture away, makes all picture layers visible and switches
-- controller input on after 30 frames (half a second).
funcFirstLayerSet()
be:sd("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
