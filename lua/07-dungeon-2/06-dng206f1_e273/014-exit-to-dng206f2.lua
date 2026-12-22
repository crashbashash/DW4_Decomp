-- matz02.lua
-- Exit to the next dungeon stage, dng206f2: when all players stand in the area and no scene is playing, starts the
-- change to its entrance 0, without a question text of its own.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng206f2", 0)
else
end
