-- matz01.lua
-- Exit area to stage stag0102: when all players stand in it and no scene is playing, the game asks whether to go
-- there, arriving at entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70002 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stag0102", 1, mswk70002)
else
end
