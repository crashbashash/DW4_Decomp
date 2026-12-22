-- n_vmon_01.lua
-- Talk of the second Veemon of the stage (copy 1), run when a player speaks to him: two pages on hard difficulty, two
-- different ones on any other. It offers no choice and sets no flag.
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
