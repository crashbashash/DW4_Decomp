-- gr2_f_luce.lua
-- Called by sequences of Lucemon: records in g_Ground whether he is on the ground (1) or flying (0). The scripts that
-- work out hits on him read it, since he only loses HP on the ground.
if not g_Ground then
    g_Ground = 0
end
if be:MDLisCallName("FLYSET") == 1 then
    g_Ground = 0
elseif be:MDLisCallName("GROUND") == 1 then
    g_Ground = 1
elseif be:MDLisCallName("FLY") == 1 then
    g_Ground = 0
end
