-- demo_digilab.lua
-- Ends a visit to the Digi-Lab: refills everybody's HP and MP and compares each player's Digimon with the one
-- digilabshop.lua noted before. If none changed, the lobby is loaded again at entrance 3; otherwise the game goes to
-- stage stagML14. Flag 364 keeps shopexit.lua from starting the lobby's sounds meanwhile.

-- While flag 364 is on, shopexit.lua starts no sounds. first.lua clears it when the party is back at entrance 3.
be:FLGset(364, 1)
local local_0
local count = 0
local count2 = 0
local local_3 = 80
be:sd("PLAYER", nil, -1, "OFCTRL")
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        count2 = count2 + 1
        -- HP and MP are refilled by adding the most each player can have.
        local maxHp = be:SYSctlPlayer("HP", "GETMHP", playerIndex, 0)
        local maxMp = be:SYSctlPlayer("MP", "GETMMP", playerIndex, 0)
        be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<" .. maxHp .. ">")
        be:sd("GAMERAM", nil, 0, "ADDMP", "I<" .. playerIndex .. ">/I<" .. maxMp .. ">")
    end
end
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
-- Wait until the message window has finished closing; the picture was already made dark by the step above.
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_CLOSE", "!=0")
for playerIndex = 0, 3 do
    -- Counters 8 to 11 hold the form each player had before the lab; count is how many have changed.
    if be:SYSisJoinPlayer(playerIndex) == 1 and be:SYSgetPlayerDigimon(playerIndex) ~= be:COUNTERget(playerIndex + 8) then
        count = count + 1
    end
end
if count == 0 then
    -- Nobody changed: start the lobby's sounds here, a different pair once Death Valley's boss is beaten (flag 3).
    if be:FLGisOn(3) == 0 then
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
    elseif be:FLGisOn(3) == 1 then
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_OFNI2")
    end
    if be:FLGisOn(3) == 0 then
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
    elseif be:FLGisOn(3) == 1 then
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_HURRY")
    end
end
if count == 0 then
    -- Back to the lobby (stagML12) at entrance 3, where first.lua plays the arrival at the device g_cydigi.
    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 30)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML12", 30)
else
    -- Somebody has a new form: on to stagML14 instead. What happens there is not shown by this stage's scripts.
    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 30)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML14", 30)
end
be:DMrun()
