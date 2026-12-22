-- matz08.lua
-- Exit area to the quest dungeon stage dngq6b01: when all players stand in it and no scene is playing, the game asks
-- whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70046 = "STCHGFONT00/font00/I<29>"
    funcStageChange("dngq6b01", 0, mswk70046, 11)
else
end
