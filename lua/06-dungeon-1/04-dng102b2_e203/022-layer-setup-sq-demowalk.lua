-- first.lua
-- Begins the stage when start.lua has set it up: starts its sounds, lets the players walk in (or arrive by the
-- 'trans' entrance at entrance 2), shows the displays and lightens the dark screen.

-- Helper of func.lua for the players' status panels, which start.lua has put up; its details are not shown here.
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
be:sd("SOUND", nil, -1, "PLAY", "DG_CAVE1")
-- At entrance 2 the players were hidden by start.lua and funcStageIn brings them in. What the 'trans' arrival looks
-- like is not known.
if be:PLAYERgetPos() == 2 then
    funcStageIn("trans")
else
    -- The players begin to walk in after a quarter of a second and stand still after one second.
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
end
-- Shows every part of the stage's picture that can be switched on and off; ALLON takes no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
-- The dark screen becomes light within half a second.
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
