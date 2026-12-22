-- matz01.lua
-- Exit of final area 1 to stage stag0304: when all players stand in the exit area and no scene is playing, asks
-- whether to go there; they arrive at entrance 2.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70020 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stag0304", 2, mswk70020)
else
end
