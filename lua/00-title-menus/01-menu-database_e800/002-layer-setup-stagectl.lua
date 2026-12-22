-- first.lua
-- Runs when the stage begins: takes the loading picture away, makes all layers of the picture visible and switches
-- the players' input on half a second later.
funcFirstLayerSet()
be:sd("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
