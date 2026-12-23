-- n_vmon_01.lua
-- Talk with the second Veemon (copy 1), started by hit_n_vmon.lua when a player hits, that is addresses, him: shows
-- two pages on the middle difficulty (hard) and two different ones on the others. He offers no trade and sets no
-- flag. What the pages say, and so why hard has its own, is not known here; the words are in the stage's texts.

-- Difficulty 1 is hard; 0 (normal) and 2 (very hard) share the other two pages.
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
