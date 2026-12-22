-- matz02.lua
-- Exit area to stage dng102b2: when all players stand in it and no scene is playing, starts the change to entrance 0
-- of that stage, with no question text of its own.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng102b2", 0)
else
end
