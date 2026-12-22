-- matz01.lua
-- Exit area to the quest dungeon's stage dngq4b1v: when all players stand in it and no scene is playing, calls the
-- stage change to that stage's entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq4b1v", 1)
end
