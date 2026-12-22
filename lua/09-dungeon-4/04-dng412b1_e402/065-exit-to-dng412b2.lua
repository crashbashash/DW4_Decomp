-- matz02.lua
-- Exit to the next block: when all players stand in the area and no scene is playing, starts the change to stage
-- dng412b2, entrance 0, without handing over a question text of its own.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng412b2", 0)
else
end
