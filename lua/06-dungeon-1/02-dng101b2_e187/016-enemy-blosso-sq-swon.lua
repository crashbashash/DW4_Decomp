-- ded_e_blosso.lua
-- When the boss Blossomon dies and at least one player still has HP, plays the victory scene and opens doors 4 and 5.
-- Sets flag 119 (boss beaten), clears flag 508 (the first death still brings an explanation) and, above the lowest
-- difficulty, sets flag 598.
local local_0
local total = 0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
    end
end
if total == 0 then
    return
end
be:sd("MODELCTRL", nil, -1, "OFCTRL")
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "sbossafter")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "e_blosso", 0, "MOVETRANS", "V<640,10,-240>/V<0,-90,0>")
be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<570,10,-230>/V<0,90,0>")
be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<570,10,-250>/V<0,90,0>")
be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<580,10,-210>/V<0,90,0>")
be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<580,10,-270>/V<0,90,0>")
be:DMsetSD("SOUND", nil, -1, "PLAY", "BT_WIN03", 200)
be:DMsetSD("PLAYER", nil, -1, "SQ_ENJOY", 240)
be:DMsetSD("MODELCTRL", "g_d1door", 4, "SQ_SWON", 370)
be:DMsetSD("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 385)
be:DMsetSD("MODELCTRL", "g_d1door", 5, "SQ_SWON", 370)
be:DMsetSD("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 385)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
be:DMsetSD("SOUND", nil, -1, "PLAY", "DG_CAVE1", 60)
be:DMrun()
be:FLGset(119, 1)
be:FLGset(508, 0)
if be:SYSgetDifficulty() > 0 then
    be:FLGset(598, 1)
end
