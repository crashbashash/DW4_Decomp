-- n_vmon_01.lua
-- Talk with the Veemon that is copy 1 of its model: shows two pages on the second difficulty (hard) and two different
-- ones on every other difficulty.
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
