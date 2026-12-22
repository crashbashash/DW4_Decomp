-- matz00.lua
-- Exit area to stage dng411b1 of dungeon 4: when all players stand in it and no scene is playing, the game asks
-- whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70039 = "STCHGFONT00/font00/I<21>"
    funcStageChange("dng411b1", 0, mswk70039, 4)
else
end
