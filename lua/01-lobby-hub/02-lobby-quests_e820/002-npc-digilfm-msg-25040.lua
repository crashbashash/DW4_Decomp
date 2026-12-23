-- quest01stop.lua
-- Calls off the quest Barbarian Cave, when the player chooses so in the talk with the quest giver (bML01015). Clears
-- the flags of the quest, so that the lobby's gates, the exit to the Commander Room and the Call Keeper's offer work
-- as usual again, and lets the Digi-Elf say a last line.

-- Quest in progress. While flag 409 is on, the region gate (mate00) does not offer the usual regions; the quest
-- givers say it is linked to the quest's dungeon.
be:FLGset(409, 0)
-- Quest under way: Barbarian Cave. No script of this stage asks for it.
be:FLGset(376, 0)
-- While flag 571 is on, the Call Keeper (n_digilff_00) does not offer to call friends.
be:FLGset(571, 0)
-- While flag 424 is on, the exit to the Commander Room (mate01) is closed and start.lua switches g_cytrerp2 off.
be:FLGset(424, 0)
-- Closes the talk with the choice; then the quest giver, copy 1 of n_digilfm, says that one may come back.
funcCloseMessage("talk", "n_digilfm", "デジルフ", 1, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
mswk25040 = "TALKFONT02/font00/I<261>"
funcOneMessage(mswk25040)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
-- Shows the players' displays again.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
-- The device that is off while flag 424 is on, like the exit to the Commander Room. It works again at once, without
-- entering the lobby anew.
be:DMsetSD("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
be:DMrun()
