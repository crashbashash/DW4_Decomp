-- matz03.lua
-- Exit from the quest dungeon to stage stagML11, entrance 0: asks the players whether to go there. It works when all
-- players stand in the exit area and no scene is playing.
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70027 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stagML11", 0, mswk70027)
else
end
