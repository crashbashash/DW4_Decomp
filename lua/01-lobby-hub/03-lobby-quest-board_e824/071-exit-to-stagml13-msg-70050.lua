-- mate00.lua
-- Exit area of the lobby to the Shop Area, stage stagML13: when all players stand in it and no scene is playing, the
-- game asks whether to go there. It also clears flag 336 if it was on; no other script of this stage sets or asks for
-- that flag, and its meaning is not known.

-- 'trans': if the answer is yes, the players vanish one after the other before the stage changes.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 then
    if be:FLGisOn(336) == 1 then
        be:FLGset(336, 0)
    end
    if be:DMgetCount() == 0 then
        mswk70050 = "STCHGFONT00/font00/I<131>"
        -- The 2 is the entrance in stagML13; funcStageChange does not use the 5.
        funcStageChange("stagML13", 2, mswk70050, 5)
    end
end
