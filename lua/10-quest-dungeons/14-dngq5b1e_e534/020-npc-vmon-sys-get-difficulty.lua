-- n_vmon_01.lua
-- Talk with the second Veemon in the plaza: two pages of text without a choice, one pair on the middle difficulty and
-- another pair on the lowest and highest.
if be:SYSgetDifficulty() == 1 then
    funcOpenMessage("talk", "n_vmon", "ブイモン")
    funcOneMessage(mswk61747)
    funcOneMessage(mswk61748)
    funcCloseMessage("talk", "n_vmon", "ブイモン")
else
    funcOpenMessage("talk", "n_vmon", "ブイモン")
    funcOneMessage(mswk61756)
    funcOneMessage(mswk61757)
    funcCloseMessage("talk", "n_vmon", "ブイモン")
end
be:DMrun()
