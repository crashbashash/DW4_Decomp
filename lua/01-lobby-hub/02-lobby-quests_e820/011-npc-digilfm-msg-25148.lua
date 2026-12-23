-- treasure02.lua
-- Ends the quest Undead Yard at the Digi-Elf who gave it and pays by difficulty, share of enemies defeated and, above
-- normal, the quest's clock: Bits, or for player 1 at 100 percent a new Digimon form (normal, hard) or a Speed Chip
-- (very hard) instead. Mostly sets the quest-done flag 427 (normal), 434 (hard) or 441 (very hard). If player 1's
-- folder is full, the chip waits and the quest stays under way.
mswk25148 = "TALKFONT02/font00/I<278>"
mswk25149 = "TALKFONT02/font00/I<343>"
mswk25150 = "TALKFONT02/font00/I<342>"
mswk25151 = "TALKFONT02/font00/I<356>"
mswk25152 = "TALKFONT01/font00/I<280>"
mswk25153 = "TALKFONT01/font00/I<281>"
mswk25154 = "TALKFONT01/font00/I<325>"
mswk25155 = "TALKFONT01/font00/I<357>"
mswk25156 = "TALKFONT01/font00/I<358>"
mswk25157 = "TALKFONT01/font00/I<359>"
mswk25158 = "TALKFONT01/font00/I<360>"
mswk25159 = "TALKFONT01/font00/I<361>"
mswk25160 = "TALKFONT01/font00/I<362>"
mswk25161 = "TALKFONT01/font00/I<363>"
mswk25162 = "TALKFONT01/font00/I<364>"
mswk25163 = "TALKFONT01/font00/I<365>"
mswk25164 = "TALKFONT01/font00/I<281>"
mswk25165 = "TALKFONT01/font00/I<366>"
mswk25166 = "TALKFONT01/font00/I<308>"
mswk25167 = "TALKFONT01/font00/I<309>"
mswk25168 = "TALKFONT01/font00/I<311>"
mswk25169 = "TALKFONT01/font00/I<325>"
mswk25170 = "TALKFONT01/font00/I<309>"
mswk25171 = "TALKFONT01/font00/I<367>"
mswk25172 = "TALKFONT01/font00/I<326>"
mswk25173 = "TALKFONT01/font00/I<328>"
mswk25174 = "TALKFONT01/font00/I<368>"
mswk25175 = "TALKFONT01/font00/I<369>"
mswk25371 = "TALKFONT02/font00/I<370>"
mswk25372 = "TALKFONT02/font00/I<371>"
mswk25373 = "TALKFONT01/font00/I<310>"
local local_0
-- The points that count as 100 percent: 279 on normal, 302 on hard and very hard.
if be:SYSgetDifficulty() == 0 then
    local_0 = 279
elseif be:SYSgetDifficulty() == 1 then
    local_0 = 302
elseif be:SYSgetDifficulty() == 2 then
    local_0 = 302
end
local total = 0
local local_2
-- Counters 3 to 6 hold the quest points of players 1 to 4, earned by defeating enemies. Only those who play are added
-- up.
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:COUNTERget(playerIndex + 3)
    end
end
-- The percentage reached. The steps below are exactly 100, from 80 up, and less.
local local_3 = total * 100 / local_0
local local_4 = 0
local local_5 = 0
local local_6
-- Which of forms 0 to 3 of player 1 has the most experience; local_4 decides which new form he gets.
for species = 0, 3 do
    local local_10 = be:SYSctlShinka("GETEXP", 0, species)
    if local_10 > local_5 then
        local_4 = species
        local_5 = local_10
    end
end
-- The quest is over: 409 quest in progress, 377 Undead Yard under way, 385 its middle, 571 and 424 quest in progress.
-- 409 and 424 kept lobby exits closed.
be:FLGset(409, 0)
be:FLGset(377, 0)
be:FLGset(385, 0)
be:FLGset(571, 0)
be:FLGset(424, 0)
-- The lobby device g_cytrerp2 works again; it is off while a quest is in progress.
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
funcCloseMessage("talk", "n_digilfm", "デジルフ", 2, "noturn")
if be:SYSgetDifficulty() == 0 then
    if local_3 == 100 then
        -- With flag 554 on, there is only money instead of a new form. This script never sets it; where it is set is
        -- not known.
        if be:FLGisOn(554) == 0 then
            if be:SYSgetPlayerNinzu() == 1 then
                if local_4 == 0 then
                    -- Flags 415 and 417 to 420 belong to the quest board. In this stage start.lua asks for flag 415.
                    -- The same lines come back in every branch.
                    be:FLGset(415, 0)
                    be:FLGset(417, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    -- Quest done on normal. start.lua copies it to flag 928 (434 to 929, 441 to 930).
                    be:FLGset(427, 1)
                    -- Form 6 is WarGreymon. If player 1 has it already, he gets 2000 Bits instead.
                    if be:SYSisGetShinkaDigimon(0, 6) == 0 then
                        -- A jingle, the message about the reward, then the players' displays and the lobby's sounds
                        -- come back. All branches do the same.
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25156)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 6)
                    elseif be:SYSisGetShinkaDigimon(0, 6) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25154)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 2000)
                    end
                elseif local_4 == 1 then
                    be:FLGset(415, 0)
                    be:FLGset(417, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(427, 1)
                    -- Form 7 is ClavisAngemon.
                    if be:SYSisGetShinkaDigimon(0, 7) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25157)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 7)
                    elseif be:SYSisGetShinkaDigimon(0, 7) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25154)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 2000)
                    end
                elseif local_4 == 2 then
                    be:FLGset(415, 0)
                    be:FLGset(417, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(427, 1)
                    -- Form 5 is HerculesKabuterimon.
                    if be:SYSisGetShinkaDigimon(0, 5) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25158)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 5)
                    elseif be:SYSisGetShinkaDigimon(0, 5) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25154)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 2000)
                    end
                elseif local_4 == 3 then
                    be:FLGset(415, 0)
                    be:FLGset(417, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(427, 1)
                    -- Form 4 is WereGarurumon.
                    if be:SYSisGetShinkaDigimon(0, 4) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25159)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 4)
                    elseif be:SYSisGetShinkaDigimon(0, 4) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25154)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 2000)
                    end
                end
            -- Two or more players: player 1 gets the form, the others 2000 Bits each. If he has the form already, all
            -- get 2000.
            elseif be:SYSgetPlayerNinzu() >= 2 then
                if local_4 == 0 then
                    be:FLGset(415, 0)
                    be:FLGset(417, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(427, 1)
                    if be:SYSisGetShinkaDigimon(0, 6) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25160)
                        funcOneMessage(mswk25155)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 6)
                        be:SYSctlBit("ADD", 1, 2000)
                        be:SYSctlBit("ADD", 2, 2000)
                        be:SYSctlBit("ADD", 3, 2000)
                    elseif be:SYSisGetShinkaDigimon(0, 6) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25154)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 2000)
                        be:SYSctlBit("ADD", 1, 2000)
                        be:SYSctlBit("ADD", 2, 2000)
                        be:SYSctlBit("ADD", 3, 2000)
                    end
                elseif local_4 == 1 then
                    be:FLGset(415, 0)
                    be:FLGset(417, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(427, 1)
                    if be:SYSisGetShinkaDigimon(0, 7) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25161)
                        funcOneMessage(mswk25155)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 7)
                        be:SYSctlBit("ADD", 1, 2000)
                        be:SYSctlBit("ADD", 2, 2000)
                        be:SYSctlBit("ADD", 3, 2000)
                    elseif be:SYSisGetShinkaDigimon(0, 7) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25154)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 2000)
                        be:SYSctlBit("ADD", 1, 2000)
                        be:SYSctlBit("ADD", 2, 2000)
                        be:SYSctlBit("ADD", 3, 2000)
                    end
                elseif local_4 == 2 then
                    be:FLGset(415, 0)
                    be:FLGset(417, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(427, 1)
                    if be:SYSisGetShinkaDigimon(0, 5) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25162)
                        funcOneMessage(mswk25155)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 5)
                        be:SYSctlBit("ADD", 1, 2000)
                        be:SYSctlBit("ADD", 2, 2000)
                        be:SYSctlBit("ADD", 3, 2000)
                    elseif be:SYSisGetShinkaDigimon(0, 5) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25154)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 2000)
                        be:SYSctlBit("ADD", 1, 2000)
                        be:SYSctlBit("ADD", 2, 2000)
                        be:SYSctlBit("ADD", 3, 2000)
                    end
                elseif local_4 == 3 then
                    -- Unlike the other branches, this one does not set flag 427, so the quest is not marked as done
                    -- here.
                    be:FLGset(415, 0)
                    be:FLGset(417, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    if be:SYSisGetShinkaDigimon(0, 4) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25163)
                        funcOneMessage(mswk25155)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 4)
                        be:SYSctlBit("ADD", 1, 2000)
                        be:SYSctlBit("ADD", 2, 2000)
                        be:SYSctlBit("ADD", 3, 2000)
                    elseif be:SYSisGetShinkaDigimon(0, 4) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25154)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 2000)
                        be:SYSctlBit("ADD", 1, 2000)
                        be:SYSctlBit("ADD", 2, 2000)
                        be:SYSctlBit("ADD", 3, 2000)
                    end
                end
            end
        -- Flag 554 is on: 2000 Bits for each player, and flag 427 is not set here.
        elseif be:FLGisOn(554) == 1 then
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25154)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            be:SYSctlBit("ADD", 0, 2000)
            be:SYSctlBit("ADD", 1, 2000)
            be:SYSctlBit("ADD", 2, 2000)
            be:SYSctlBit("ADD", 3, 2000)
        end
    -- Normal, 80 percent or more: 500 Bits each.
    elseif local_3 >= 80 then
        be:FLGset(415, 0)
        be:FLGset(417, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(427, 1)
        be:SYSctlBit("ADD", 0, 500)
        be:SYSctlBit("ADD", 1, 500)
        be:SYSctlBit("ADD", 2, 500)
        be:SYSctlBit("ADD", 3, 500)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25153)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    -- Normal, less than 80 percent: 100 Bits each.
    elseif local_3 >= 0 then
        be:FLGset(415, 0)
        be:FLGset(417, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(427, 1)
        be:SYSctlBit("ADD", 0, 100)
        be:SYSctlBit("ADD", 1, 100)
        be:SYSctlBit("ADD", 2, 100)
        be:SYSctlBit("ADD", 3, 100)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25152)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    end
elseif be:SYSgetDifficulty() == 1 then
    -- Counter 0 is the quest's clock. The best rewards on hard need 600 or more; its unit is not shown here.
    if be:COUNTERget(0) >= 600 then
        if local_3 == 100 then
            -- Flag 555 does on hard what 554 does on normal: only money, no new form. This script never sets it.
            if be:FLGisOn(555) == 0 then
                if be:SYSgetPlayerNinzu() == 1 then
                    -- On hard the forms are swapped in pairs compared with normal: 0 gives form 7, 1 gives 6, 2 gives
                    -- 4, 3 gives 5. The money instead is 5000 Bits.
                    if local_4 == 0 then
                        be:FLGset(415, 0)
                        be:FLGset(417, 0)
                        be:FLGset(418, 0)
                        be:FLGset(419, 0)
                        be:FLGset(420, 0)
                        be:FLGset(434, 1)
                        if be:SYSisGetShinkaDigimon(0, 7) == 0 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25157)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlShinka("SETSHINKA", 0, 7)
                        elseif be:SYSisGetShinkaDigimon(0, 7) == 1 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25167)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlBit("ADD", 0, 5000)
                        end
                    elseif local_4 == 1 then
                        be:FLGset(415, 0)
                        be:FLGset(417, 0)
                        be:FLGset(418, 0)
                        be:FLGset(419, 0)
                        be:FLGset(420, 0)
                        be:FLGset(434, 1)
                        if be:SYSisGetShinkaDigimon(0, 6) == 0 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25156)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlShinka("SETSHINKA", 0, 6)
                        elseif be:SYSisGetShinkaDigimon(0, 6) == 1 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25167)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlBit("ADD", 0, 5000)
                        end
                    elseif local_4 == 2 then
                        be:FLGset(415, 0)
                        be:FLGset(417, 0)
                        be:FLGset(418, 0)
                        be:FLGset(419, 0)
                        be:FLGset(420, 0)
                        be:FLGset(434, 1)
                        if be:SYSisGetShinkaDigimon(0, 4) == 0 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25159)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlShinka("SETSHINKA", 0, 4)
                        elseif be:SYSisGetShinkaDigimon(0, 4) == 1 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25167)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlBit("ADD", 0, 5000)
                        end
                    elseif local_4 == 3 then
                        be:FLGset(415, 0)
                        be:FLGset(417, 0)
                        be:FLGset(418, 0)
                        be:FLGset(419, 0)
                        be:FLGset(420, 0)
                        be:FLGset(434, 1)
                        if be:SYSisGetShinkaDigimon(0, 5) == 0 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25158)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlShinka("SETSHINKA", 0, 5)
                        elseif be:SYSisGetShinkaDigimon(0, 5) == 1 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25167)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlBit("ADD", 0, 5000)
                        end
                    end
                -- Two or more players on hard: the form for player 1 and 5000 Bits for each of the others, or 5000
                -- for all if he has the form.
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    if local_4 == 0 then
                        be:FLGset(415, 0)
                        be:FLGset(417, 0)
                        be:FLGset(418, 0)
                        be:FLGset(419, 0)
                        be:FLGset(420, 0)
                        be:FLGset(434, 1)
                        if be:SYSisGetShinkaDigimon(0, 7) == 0 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25161)
                            funcOneMessage(mswk25168)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlShinka("SETSHINKA", 0, 7)
                            be:SYSctlBit("ADD", 1, 5000)
                            be:SYSctlBit("ADD", 2, 5000)
                            be:SYSctlBit("ADD", 3, 5000)
                        elseif be:SYSisGetShinkaDigimon(0, 7) == 1 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25167)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlBit("ADD", 0, 5000)
                            be:SYSctlBit("ADD", 1, 5000)
                            be:SYSctlBit("ADD", 2, 5000)
                            be:SYSctlBit("ADD", 3, 5000)
                        end
                    elseif local_4 == 1 then
                        be:FLGset(415, 0)
                        be:FLGset(417, 0)
                        be:FLGset(418, 0)
                        be:FLGset(419, 0)
                        be:FLGset(420, 0)
                        be:FLGset(434, 1)
                        if be:SYSisGetShinkaDigimon(0, 6) == 0 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25160)
                            funcOneMessage(mswk25168)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlShinka("SETSHINKA", 0, 6)
                            be:SYSctlBit("ADD", 1, 5000)
                            be:SYSctlBit("ADD", 2, 5000)
                            be:SYSctlBit("ADD", 3, 5000)
                        elseif be:SYSisGetShinkaDigimon(0, 6) == 1 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25167)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlBit("ADD", 0, 5000)
                            be:SYSctlBit("ADD", 1, 5000)
                            be:SYSctlBit("ADD", 2, 5000)
                            be:SYSctlBit("ADD", 3, 5000)
                        end
                    elseif local_4 == 2 then
                        be:FLGset(415, 0)
                        be:FLGset(417, 0)
                        be:FLGset(418, 0)
                        be:FLGset(419, 0)
                        be:FLGset(420, 0)
                        be:FLGset(434, 1)
                        if be:SYSisGetShinkaDigimon(0, 4) == 0 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25163)
                            funcOneMessage(mswk25168)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlShinka("SETSHINKA", 0, 4)
                            be:SYSctlBit("ADD", 1, 5000)
                            be:SYSctlBit("ADD", 2, 5000)
                            be:SYSctlBit("ADD", 3, 5000)
                        elseif be:SYSisGetShinkaDigimon(0, 4) == 1 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25167)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlBit("ADD", 0, 5000)
                            be:SYSctlBit("ADD", 1, 5000)
                            be:SYSctlBit("ADD", 2, 5000)
                            be:SYSctlBit("ADD", 3, 5000)
                        end
                    elseif local_4 == 3 then
                        be:FLGset(415, 0)
                        be:FLGset(417, 0)
                        be:FLGset(418, 0)
                        be:FLGset(419, 0)
                        be:FLGset(420, 0)
                        be:FLGset(434, 1)
                        if be:SYSisGetShinkaDigimon(0, 5) == 0 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25162)
                            funcOneMessage(mswk25168)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlShinka("SETSHINKA", 0, 5)
                            be:SYSctlBit("ADD", 1, 5000)
                            be:SYSctlBit("ADD", 2, 5000)
                            be:SYSctlBit("ADD", 3, 5000)
                        elseif be:SYSisGetShinkaDigimon(0, 5) == 1 then
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                            funcOpenMessage("mess")
                            funcOneMessage(mswk25167)
                            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                            be:SYSctlBit("ADD", 0, 5000)
                            be:SYSctlBit("ADD", 1, 5000)
                            be:SYSctlBit("ADD", 2, 5000)
                            be:SYSctlBit("ADD", 3, 5000)
                        end
                    end
                end
            -- Flag 555 is on: 5000 Bits each, and flag 434 is not set here.
            elseif be:FLGisOn(555) == 1 then
                be:FLGset(415, 0)
                be:FLGset(417, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25167)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:SYSctlBit("ADD", 0, 5000)
                be:SYSctlBit("ADD", 1, 5000)
                be:SYSctlBit("ADD", 2, 5000)
                be:SYSctlBit("ADD", 3, 5000)
            end
        -- Hard, 80 percent or more: 1000 Bits each; below that 500.
        elseif local_3 >= 80 then
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:FLGset(434, 1)
            be:SYSctlBit("ADD", 0, 1000)
            be:SYSctlBit("ADD", 1, 1000)
            be:SYSctlBit("ADD", 2, 1000)
            be:SYSctlBit("ADD", 3, 1000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25165)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        elseif local_3 >= 0 then
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:FLGset(434, 1)
            be:SYSctlBit("ADD", 0, 500)
            be:SYSctlBit("ADD", 1, 500)
            be:SYSctlBit("ADD", 2, 500)
            be:SYSctlBit("ADD", 3, 500)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25164)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        end
    -- Hard with the clock below 600: only money, 2500, 1000 or 500 Bits each by percentage.
    elseif be:COUNTERget(0) >= 0 then
        if local_3 == 100 then
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:FLGset(434, 1)
            be:SYSctlBit("ADD", 0, 2500)
            be:SYSctlBit("ADD", 1, 2500)
            be:SYSctlBit("ADD", 2, 2500)
            be:SYSctlBit("ADD", 3, 2500)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25166)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        elseif local_3 >= 80 then
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:FLGset(434, 1)
            be:SYSctlBit("ADD", 0, 1000)
            be:SYSctlBit("ADD", 1, 1000)
            be:SYSctlBit("ADD", 2, 1000)
            be:SYSctlBit("ADD", 3, 1000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25165)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        elseif local_3 >= 0 then
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:FLGset(434, 1)
            be:SYSctlBit("ADD", 0, 500)
            be:SYSctlBit("ADD", 1, 500)
            be:SYSctlBit("ADD", 2, 500)
            be:SYSctlBit("ADD", 3, 500)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25164)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        end
    end
elseif be:SYSgetDifficulty() == 2 then
    if be:COUNTERget(0) >= 600 then
        if local_3 == 100 then
            -- Flag 556: the Speed Chip has been given before. It is set further down together with the chip.
            if be:FLGisOn(556) == 0 then
                -- Player 1's device folder is full, so the chip cannot be given now: the Digi-Elf asks to come back
                -- after making room.
                if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
                    -- What g_IFLG09 stands for is not known from this script.
                    g_IFLG09 = 0
                    if be:SYSgetPlayerNinzu() == 1 then
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 2)
                        funcOneMessage(mswk25148)
                        funcOneMessage(mswk25149)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        -- Puts the quest's flags back, so that it stays under way and the reward can be fetched
                        -- later; the lobby device goes off again.
                        be:FLGset(409, 1)
                        be:FLGset(377, 1)
                        be:FLGset(385, 1)
                        be:FLGset(571, 1)
                        be:FLGset(416, 0)
                        be:FLGset(424, 1)
                        be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                    elseif be:SYSgetPlayerNinzu() >= 2 then
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 2)
                        funcOneMessage(mswk25150)
                        funcOneMessage(mswk25151)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:FLGset(409, 1)
                        be:FLGset(377, 1)
                        be:FLGset(385, 1)
                        be:FLGset(571, 1)
                        be:FLGset(416, 0)
                        be:FLGset(424, 1)
                        be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                    end
                elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
                    be:FLGset(415, 0)
                    be:FLGset(417, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(556, 1)
                    be:FLGset(441, 1)
                    if be:SYSgetPlayerNinzu() == 1 then
                        -- Row 42 of the table abChip is the Speed Chip, gamma +240. It goes to player 1.
                        be:SYSctlDeviceFolder("SET", 0, "abChip", 42, 0, 0)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25174)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    -- Two or more players: the chip for player 1, 15000 Bits for each of the others.
                    elseif be:SYSgetPlayerNinzu() >= 2 then
                        be:SYSctlDeviceFolder("SET", 0, "abChip", 42, 0, 0)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:SYSctlBit("ADD", 2, 15000)
                        be:SYSctlBit("ADD", 3, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25175)
                        funcOneMessage(mswk25173)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                end
            -- The chip was given on an earlier completion: 15000 Bits each instead.
            elseif be:FLGisOn(556) == 1 then
                be:FLGset(415, 0)
                be:FLGset(417, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                be:SYSctlBit("ADD", 0, 15000)
                be:SYSctlBit("ADD", 1, 15000)
                be:SYSctlBit("ADD", 2, 15000)
                be:SYSctlBit("ADD", 3, 15000)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25172)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            end
        -- Very hard, 80 percent or more: 5000 Bits each; below that 2000.
        elseif local_3 >= 80 then
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:FLGset(441, 1)
            be:SYSctlBit("ADD", 0, 5000)
            be:SYSctlBit("ADD", 1, 5000)
            be:SYSctlBit("ADD", 2, 5000)
            be:SYSctlBit("ADD", 3, 5000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25170)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        elseif local_3 > 0 then
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:FLGset(441, 1)
            be:SYSctlBit("ADD", 0, 2000)
            be:SYSctlBit("ADD", 1, 2000)
            be:SYSctlBit("ADD", 2, 2000)
            be:SYSctlBit("ADD", 3, 2000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25169)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        -- Very hard with no enemy defeated at all: a special reward of 10000 Bits each.
        else
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:FLGset(441, 1)
            be:SYSctlBit("ADD", 0, 10000)
            be:SYSctlBit("ADD", 1, 10000)
            be:SYSctlBit("ADD", 2, 10000)
            be:SYSctlBit("ADD", 3, 10000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25373)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        end
    -- Very hard with the clock below 600: only money, 7500, 5000 or 2000 Bits each by percentage.
    elseif be:COUNTERget(0) >= 0 then
        if local_3 == 100 then
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:FLGset(441, 1)
            be:SYSctlBit("ADD", 0, 7500)
            be:SYSctlBit("ADD", 1, 7500)
            be:SYSctlBit("ADD", 2, 7500)
            be:SYSctlBit("ADD", 3, 7500)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25171)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        elseif local_3 >= 80 then
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:FLGset(441, 1)
            be:SYSctlBit("ADD", 0, 5000)
            be:SYSctlBit("ADD", 1, 5000)
            be:SYSctlBit("ADD", 2, 5000)
            be:SYSctlBit("ADD", 3, 5000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25170)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        elseif local_3 > 0 then
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:FLGset(441, 1)
            be:SYSctlBit("ADD", 0, 2000)
            be:SYSctlBit("ADD", 1, 2000)
            be:SYSctlBit("ADD", 2, 2000)
            be:SYSctlBit("ADD", 3, 2000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25169)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        -- Nobody defeated anything: 10000 Bits each. Here the Digi-Elf first says that he is surprised; the branch
        -- above leaves that talk out.
        else
            be:FLGset(415, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:FLGset(441, 1)
            be:SYSctlBit("ADD", 0, 10000)
            be:SYSctlBit("ADD", 1, 10000)
            be:SYSctlBit("ADD", 2, 10000)
            be:SYSctlBit("ADD", 3, 10000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 2)
            funcOneMessage(mswk25371)
            funcOneMessage(mswk25372)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 2)
            funcOpenMessage("mess")
            funcOneMessage(mswk25373)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 2)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        end
    end
end
-- Starts the scene with the messages and sounds listed above. Flags, money and items were already set at once.
be:DMrun()
