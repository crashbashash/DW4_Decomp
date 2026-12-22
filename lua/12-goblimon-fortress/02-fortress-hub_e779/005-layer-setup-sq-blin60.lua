-- first.lua
-- Runs when the stage begins: brings the players in the same way at entrances 0, 1 and 2, sets up their status
-- displays, makes the picture layers visible and fades the screen in from dark.
if be:PLAYERgetPos() == 0 then
    funcStageIn("stay")
elseif be:PLAYERgetPos() == 1 then
    funcStageIn("stay")
elseif be:PLAYERgetPos() == 2 then
    funcStageIn("stay")
end
funcPlayerStatusSet()
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN60", 5)
