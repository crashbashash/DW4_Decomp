-- first.lua
-- Runs when the stage begins: sets up the players' status, starts the dungeon's background sounds, lets the players
-- walk in (or arrive by the 'trans' entrance if they come in at entrance 2), shows the picture layers and fades in
-- from black.
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
be:sd("SOUND", nil, -1, "PLAY", "DG_CAVE3")
if be:PLAYERgetPos() == 2 then
    funcStageIn("trans")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
end
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
