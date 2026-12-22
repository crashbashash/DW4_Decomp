-- mate00.lua
-- Exit area of the lobby: when all players stand in it, flag 336 is cleared if it was on, and, if no scene is
-- playing, the game asks whether to go to stage stagML13.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 then
    if be:FLGisOn(336) == 1 then
        be:FLGset(336, 0)
    end
    if be:DMgetCount() == 0 then
        mswk70050 = "STCHGFONT00/font00/I<131>"
        funcStageChange("stagML13", 2, mswk70050, 5)
    end
end
