-- matz16.lua
-- Exit from the dungeon to stage stagML11: when all players stand in the area and no scene is playing, sets flag 389
-- (the middle of the quest Dungeon of Doom) and asks whether to leave.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    be:FLGset(389, 1)
    mswk70051 = "STCHGFONT00/font00/I<12>"
    funcStageChange("stagML11", 0, mswk70051)
end
