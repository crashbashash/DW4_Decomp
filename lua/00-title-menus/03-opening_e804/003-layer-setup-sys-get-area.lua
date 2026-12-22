-- first.lua
-- Runs when the opening movie stage begins: sets the scene camera, prepares the picture layers and plays the opening
-- movie of the game's region (Japan, America or Europe). Controller input is switched on 120 frames later, about two
-- seconds.
be:sd("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
funcFirstLayerSet()
if be:SYSgetArea() == 0 then
    be:sd("MOVIE", nil, -1, "PLAY", "AJP_opening.sfd")
elseif be:SYSgetArea() == 1 then
    be:sd("MOVIE", nil, -1, "PLAY", "AUS_opening.sfd")
elseif be:SYSgetArea() == 2 then
    be:sd("MOVIE", nil, -1, "PLAY", "AEU_opening.sfd")
end
be:sd("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 120)
