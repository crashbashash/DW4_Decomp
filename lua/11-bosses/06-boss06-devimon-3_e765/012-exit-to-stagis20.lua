-- matz01.lua
-- Exit through the return gate that appears after Devimon's defeat: when all players stand in the area, the gate is
-- there and no scene is playing, asks whether to go to stage stagIS20.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:MDLisLive("g_dreturngate", 0) == 1 and be:DMgetCount() == 0 then
    mswk70027 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stagIS20", 0, mswk70027)
end
