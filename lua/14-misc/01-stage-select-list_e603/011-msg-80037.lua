-- lv16.lua
-- Sets the experience of every player in the game to the amount worked out for level 16, then shows a message and
-- ends the talk. Run from the first page of choices of the Digi-Elf (n_digilfm) number 0.
local local_0 = 15
local local_1 = local_0 * local_0 * local_0 + 140 * (local_0 * local_0) + 200 * local_0
local local_2
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:SYSctlPlayer("EXP", "SET", playerIndex, local_1)
    end
end
funcOneMessage(mswk80037)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMrun()
