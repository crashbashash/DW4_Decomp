-- fieldquest.lua
-- Developers' shortcut, last line of the time menu of the Digi-Elf n_digilff number 0: sets the flags of the field
-- quest, among them the valley river event (97) and its end (98). It works only if at least one player is level 16 or
-- higher; otherwise a message says that the level is too low.
local local_0
local count = 0
for playerIndex = 0, 3 do
    -- Counts the players of level 16 or higher; one is enough. Why it is 16 is not known.
    if be:SYSisJoinPlayer(playerIndex) == 1 and be:SYSgetPlayerLevel(playerIndex) >= 16 then
        count = count + 1
    end
end
if count ~= 0 then
    -- 97: valley river event, 98: that event done, 64: talk at a shop counter. What 63 stands for is not known. No
    -- script of this stage asks for them.
    be:FLGset(97, 1)
    be:FLGset(63, 1)
    be:FLGset(98, 1)
    be:FLGset(64, 1)
    mswk80025 = "TALKFONT02/font00/I<41>"
    funcOneMessage(mswk80025)
    funcCloseMessage("talk", "n_digilff", "デジルフ")
    be:DMrun()
-- Nobody has reached level 16: no flag is set, a message says why.
else
    mswk80026 = "TALKFONT02/font00/I<42>"
    funcOneMessage(mswk80026)
    funcCloseMessage("talk", "n_digilff", "デジルフ")
    be:DMrun()
end
