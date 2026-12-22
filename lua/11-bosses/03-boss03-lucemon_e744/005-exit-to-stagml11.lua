-- matz01.lua
-- Exit of Lucemon's arena: when all players stand in the area, the return gate is there and no scene is playing, the
-- game asks whether to go to stage stagML11.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:MDLisLive("g_dreturngate", 0) == 1 and be:DMgetCount() == 0 then
    mswk70027 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stagML11", 0, mswk70027)
else
end
