-- matz01.lua
-- Exit area of the boss stage: when all players stand in it, the boss gate that appears after Devimon's defeat is
-- there and no scene is playing, asks whether to go on to stage stagBS05.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:MDLisLive("g_dbossgate", 0) == 1 and be:DMgetCount() == 0 then
    mswk70056 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stagBS05", 0, mswk70056)
end
