-- matz01.lua
-- The return gate in Apocalymon's room. Once it is there and everybody stands on it, it asks whether to go back to
-- the Terminal Area.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:MDLisLive("g_dreturngate", 0) == 1 and be:DMgetCount() == 0 then
    mswk70027 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stagML11", 0, mswk70027)
else
end
