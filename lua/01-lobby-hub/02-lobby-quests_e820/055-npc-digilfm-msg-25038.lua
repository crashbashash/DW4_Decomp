-- quest01.lua
-- Starts the quest Barbarian Cave when the player accepts it in the talk with the Digi-Elf (bML01013, or bML01014
-- while another quest is in progress). Marks this quest as under way, clears the marks of all others, turns two lobby
-- devices off and lets him say his closing lines. From then on the lobby gate leads to the dungeon.

-- Flag 409: a quest is in progress. While it is on, the lobby gate (mate00) no longer offers the four regions. Flag
-- 376: it is Barbarian Cave.
be:FLGset(409, 1)
be:FLGset(376, 1)
-- Flag 571: a quest is in progress, too. While it is on, the first Digi-Elf, the Call Keeper, does not offer to call
-- friends (bML01007).
be:FLGset(571, 1)
-- Flags 71 and 72 are noted as states of a city gate or lever; no script of this stage asks for them.
be:FLGset(71, 0)
be:FLGset(72, 0)
-- Flag 424 closes the exit to stagML02 (mate01) while a quest is in progress.
be:FLGset(424, 1)
-- g_cytrerp2 is the device that start.lua turns on only while flag 424 is off.
be:DMsetSD("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
-- What the device g_cyexit is for is not shown here.
be:DMsetSD("MODELCTRL", "g_cyexit", 0, "SQ_POWEROF")
-- Forgets the place the return gate led to, so the party cannot go back to where it was before the quest.
be:SYSsetGateStage("GateOff", -1)
-- Counter 2 remembers which dungeon flags 100 to 299 belong to; 0 makes it forget the last one.
be:COUNTERset(2, 0)
-- Flags 572 to 575 are noted as steps in the chain of quests; no script of this stage asks for them.
be:FLGset(572, 0)
be:FLGset(573, 0)
be:FLGset(574, 0)
be:FLGset(575, 0)
-- Flags 377 to 381: the other five quests are not under way.
be:FLGset(377, 0)
be:FLGset(378, 0)
be:FLGset(379, 0)
be:FLGset(380, 0)
be:FLGset(381, 0)
-- Flags 385 to 389: the middle of those quests has not been reached.
be:FLGset(385, 0)
be:FLGset(386, 0)
be:FLGset(387, 0)
be:FLGset(388, 0)
be:FLGset(389, 0)
-- Takes key item 11, the offering, away from the party.
be:SYSctlFlagFolder("CLR", 11)
-- Closes the window of the talk with the choice and opens a new one for the closing lines: hurry, and the gate now
-- leads to the dungeon.
funcCloseMessage("talk", "n_digilfm", "デジルフ", 1, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
mswk25038 = "TALKFONT02/font00/I<258>"
funcOneMessage(mswk25038)
mswk25039 = "TALKFONT02/font00/I<259>"
funcOneMessage(mswk25039)
mswk25091 = "TALKFONT02/font00/I<260>"
funcOneMessage(mswk25091)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
-- Shows the players' displays again, which are hidden during a talk.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMrun()
