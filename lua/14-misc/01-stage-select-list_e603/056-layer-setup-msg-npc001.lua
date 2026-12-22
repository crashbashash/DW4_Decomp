-- first.lua
-- Runs when the stage begins: plays the players' entrance if they arrive at entrance 0, sets up their status, makes
-- the picture's layers visible and fades in from dark. It also defines two speaker names for the talks.
mswkNPC001 = "TALKFONT03/font00/I<43>"
mswkNPC025 = "TALKFONT03/font00/I<44>"
if be:PLAYERgetPos() == 0 then
    funcStageIn("trans")
end
funcPlayerStatusSet()
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN60", 5)
