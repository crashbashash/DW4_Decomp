-- treasure04.lua
-- Ends the quest Captive Dungeon in the talk with its quest giver, a Digi-Elf, and pays the reward: money (Bit), a
-- new Digimon form or a board. It depends on the difficulty, on the reward grade in flags 563 to 566 (set outside
-- this stage) and on one or two players. Mostly sets the done flag 429 (normal), 436 (hard) or 443 (very hard). With
-- a full equipment folder the board is held back and the quest stays open.
mswk25204 = "TALKFONT02/font00/I<278>"
mswk25205 = "TALKFONT02/font00/I<343>"
mswk25206 = "TALKFONT02/font00/I<342>"
mswk25207 = "TALKFONT02/font00/I<356>"
mswk25208 = "TALKFONT01/font00/I<380>"
mswk25209 = "TALKFONT01/font00/I<366>"
mswk25210 = "TALKFONT01/font00/I<381>"
mswk25211 = "TALKFONT01/font00/I<281>"
mswk25212 = "TALKFONT01/font00/I<282>"
mswk25213 = "TALKFONT01/font00/I<309>"
mswk25214 = "TALKFONT01/font00/I<382>"
mswk25215 = "TALKFONT01/font00/I<311>"
mswk25216 = "TALKFONT01/font00/I<383>"
mswk25217 = "TALKFONT01/font00/I<384>"
mswk25218 = "TALKFONT01/font00/I<385>"
mswk25219 = "TALKFONT01/font00/I<386>"
mswk25220 = "TALKFONT01/font00/I<387>"
mswk25221 = "TALKFONT01/font00/I<388>"
mswk25222 = "TALKFONT01/font00/I<389>"
mswk25223 = "TALKFONT01/font00/I<325>"
mswk25224 = "TALKFONT01/font00/I<309>"
mswk25225 = "TALKFONT01/font00/I<326>"
mswk25226 = "TALKFONT01/font00/I<310>"
mswk25227 = "TALKFONT01/font00/I<328>"
mswk25228 = "TALKFONT01/font00/I<312>"
mswk25229 = "TALKFONT01/font00/I<376>"
mswk25230 = "TALKFONT01/font00/I<375>"
mswk25231 = "TALKFONT01/font00/I<390>"
mswk25232 = "TALKFONT01/font00/I<391>"
mswk25233 = "TALKFONT01/font00/I<392>"
mswk25234 = "TALKFONT01/font00/I<393>"
mswk25235 = "TALKFONT01/font00/I<394>"
mswk25236 = "TALKFONT01/font00/I<395>"
mswk25237 = "TALKFONT01/font00/I<396>"
mswk25238 = "TALKFONT01/font00/I<397>"
mswk25239 = "TALKFONT01/font00/I<398>"
mswk25240 = "TALKFONT01/font00/I<399>"
mswk25241 = "TALKFONT01/font00/I<400>"
mswk25242 = "TALKFONT01/font00/I<401>"
mswk25243 = "TALKFONT01/font00/I<402>"
mswk25244 = "TALKFONT01/font00/I<403>"
local local_0 = 0
local local_1 = 0
local local_2
-- Finds which of forms 0 to 3 has the most experience with player 1; local_0 keeps its number and later decides which
-- new form he gets.
for species = 0, 3 do
    local local_6 = be:SYSctlShinka("GETEXP", 0, species)
    if local_6 > local_1 then
        local_0 = species
        local_1 = local_6
    end
end
-- The quest is over: 409 is quest in progress, 379 Captive Dungeon under way, 387 its middle part.
be:FLGset(409, 0)
be:FLGset(379, 0)
be:FLGset(387, 0)
-- While 571 is on, the first Digi-Elf does not lead on to her offer to call friends (bML01007.lua); while 424 is on,
-- the exit to stagML02 is closed.
be:FLGset(571, 0)
be:FLGset(424, 0)
-- The lobby device g_cytrerp2 works again; start.lua keeps it off while flag 424 is on.
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
funcCloseMessage("talk", "n_digilfm", "デジルフ", 4, "noturn")
if be:SYSgetDifficulty() == 0 then
    -- Normal difficulty: money only. Flag 565 is the best grade here (3000), 564 the middle one (1000), otherwise
    -- 200.
    if be:FLGisOn(565) == 1 then
        -- Clears the quest board sub-flags 415, 416, 417, 419 and 420, but not 418, which this quest giver's own talk
        -- sets. In this stage start.lua asks for 415.
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        -- Captive Dungeon is done on normal; start.lua copies this into flag 928 (436 into 929, 443 into 930).
        be:FLGset(429, 1)
        be:SYSctlBit("ADD", 0, 3000)
        be:SYSctlBit("ADD", 1, 3000)
        -- The same ending for every reward: jingle, message with the reward, players' displays back, lobby sounds
        -- again.
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25210)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    elseif be:FLGisOn(564) == 1 then
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(429, 1)
        be:SYSctlBit("ADD", 0, 1000)
        be:SYSctlBit("ADD", 1, 1000)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25209)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    else
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(429, 1)
        be:SYSctlBit("ADD", 0, 200)
        be:SYSctlBit("ADD", 1, 200)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25208)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    end
elseif be:SYSgetDifficulty() == 1 then
    -- Hard: flag 566 is the best grade, then 565, 564 and 563. With none of them on there is no reward and no done
    -- flag.
    if be:FLGisOn(566) == 1 then
        -- While 567 is off, a new form can be won; while it is on, only money is paid. No script of this stage sets
        -- it.
        if be:FLGisOn(567) == 0 then
            if be:SYSgetPlayerNinzu() == 1 then
                -- Playing alone: the form with the most experience decides the prize. For form 0 it is form 9,
                -- Alphamon.
                if local_0 == 0 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(436, 1)
                    if be:SYSisGetShinkaDigimon(0, 9) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25217)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 9)
                    -- Player 1 already has that form, so he gets 7000 Bit instead.
                    elseif be:SYSisGetShinkaDigimon(0, 9) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25214)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 7000)
                    end
                -- For forms 1 and 2 the prize is form 8, Beelzemon BM.
                elseif local_0 == 1 or local_0 == 2 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(436, 1)
                    if be:SYSisGetShinkaDigimon(0, 8) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25218)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 8)
                    elseif be:SYSisGetShinkaDigimon(0, 8) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25214)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 7000)
                    end
                -- For form 3 the prize is form 13, MetalGarurumon.
                elseif local_0 == 3 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(436, 1)
                    if be:SYSisGetShinkaDigimon(0, 13) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25219)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 13)
                    elseif be:SYSisGetShinkaDigimon(0, 13) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25214)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 7000)
                    end
                end
            -- With two players the same forms go to player 1 only, and player 2 gets 7000 Bit. If player 1 has the
            -- form, both get the money.
            elseif be:SYSgetPlayerNinzu() >= 2 then
                if local_0 == 0 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(436, 1)
                    if be:SYSisGetShinkaDigimon(0, 9) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25220)
                        funcOneMessage(mswk25216)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 9)
                        be:SYSctlBit("ADD", 1, 7000)
                    elseif be:SYSisGetShinkaDigimon(0, 9) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25214)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 7000)
                        be:SYSctlBit("ADD", 1, 7000)
                    end
                elseif local_0 == 1 or local_0 == 2 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(436, 1)
                    if be:SYSisGetShinkaDigimon(0, 8) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25221)
                        funcOneMessage(mswk25216)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 8)
                        be:SYSctlBit("ADD", 1, 7000)
                    elseif be:SYSisGetShinkaDigimon(0, 8) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25214)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 7000)
                        be:SYSctlBit("ADD", 1, 7000)
                    end
                elseif local_0 == 3 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(436, 1)
                    if be:SYSisGetShinkaDigimon(0, 13) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25222)
                        funcOneMessage(mswk25216)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 13)
                        be:SYSctlBit("ADD", 1, 7000)
                    elseif be:SYSisGetShinkaDigimon(0, 13) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25214)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 7000)
                        be:SYSctlBit("ADD", 1, 7000)
                    end
                end
            end
        -- Best grade with flag 567 on: 7000 Bit for each, no form, and the done flag is not set here.
        elseif be:FLGisOn(567) == 1 then
            be:FLGset(415, 0)
            be:FLGset(416, 0)
            be:FLGset(417, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25214)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            be:SYSctlBit("ADD", 0, 7000)
            be:SYSctlBit("ADD", 1, 7000)
        end
    -- Second grade on hard: the same forms as above, but the money is 5000 Bit instead of 7000.
    elseif be:FLGisOn(565) == 1 then
        -- Flag 568 does for this grade what 567 does for the best one: while it is on, only money is paid.
        if be:FLGisOn(568) == 0 then
            if be:SYSgetPlayerNinzu() == 1 then
                if local_0 == 0 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(436, 1)
                    if be:SYSisGetShinkaDigimon(0, 9) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25217)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 9)
                    elseif be:SYSisGetShinkaDigimon(0, 9) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25213)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 5000)
                    end
                elseif local_0 == 1 or local_0 == 2 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(436, 1)
                    if be:SYSisGetShinkaDigimon(0, 8) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25218)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 8)
                    elseif be:SYSisGetShinkaDigimon(0, 8) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25213)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 5000)
                    end
                elseif local_0 == 3 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(436, 1)
                    if be:SYSisGetShinkaDigimon(0, 13) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25219)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 13)
                    elseif be:SYSisGetShinkaDigimon(0, 13) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25213)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 5000)
                    end
                end
            elseif be:SYSgetPlayerNinzu() >= 2 then
                if local_0 == 0 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(436, 1)
                    if be:SYSisGetShinkaDigimon(0, 9) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25220)
                        funcOneMessage(mswk25215)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 9)
                        be:SYSctlBit("ADD", 1, 5000)
                    elseif be:SYSisGetShinkaDigimon(0, 9) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25213)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 5000)
                        be:SYSctlBit("ADD", 1, 5000)
                    end
                elseif local_0 == 1 or local_0 == 2 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(436, 1)
                    if be:SYSisGetShinkaDigimon(0, 8) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25221)
                        funcOneMessage(mswk25215)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 8)
                        be:SYSctlBit("ADD", 1, 5000)
                    elseif be:SYSisGetShinkaDigimon(0, 8) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25213)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 5000)
                        be:SYSctlBit("ADD", 1, 5000)
                    end
                elseif local_0 == 3 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(436, 1)
                    if be:SYSisGetShinkaDigimon(0, 13) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25222)
                        funcOneMessage(mswk25215)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 13)
                        be:SYSctlBit("ADD", 1, 5000)
                    elseif be:SYSisGetShinkaDigimon(0, 13) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25213)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 5000)
                        be:SYSctlBit("ADD", 1, 5000)
                    end
                end
            end
        -- Second grade with flag 568 on: 5000 Bit for each, no form.
        elseif be:FLGisOn(568) == 1 then
            be:FLGset(415, 0)
            be:FLGset(416, 0)
            be:FLGset(417, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25213)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            be:SYSctlBit("ADD", 0, 5000)
            be:SYSctlBit("ADD", 1, 5000)
        end
    -- The two lower grades on hard give money only: 1500 Bit with flag 564, 500 with flag 563.
    elseif be:FLGisOn(564) == 1 then
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(436, 1)
        be:SYSctlBit("ADD", 0, 1500)
        be:SYSctlBit("ADD", 1, 1500)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25212)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    elseif be:FLGisOn(563) == 1 then
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(436, 1)
        be:SYSctlBit("ADD", 0, 500)
        be:SYSctlBit("ADD", 1, 500)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25211)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    end
elseif be:SYSgetDifficulty() == 2 then
    -- Very hard, flag 566: a new form or 10000 Bit. It is asked for before 565, whose prize is a board or 15000 Bit.
    if be:FLGisOn(566) == 1 then
        -- While 569 is off, a new form can be won; while it is on, only money is paid. No script of this stage sets
        -- it.
        if be:FLGisOn(569) == 0 then
            if be:SYSgetPlayerNinzu() == 1 then
                -- If form 0 or 2 has the most experience, the prize is form 11, Imperialdramon FM.
                if local_0 == 0 or local_0 == 2 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(443, 1)
                    if be:SYSisGetShinkaDigimon(0, 11) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25229)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 11)
                    elseif be:SYSisGetShinkaDigimon(0, 11) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25226)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 10000)
                    end
                -- If form 1 or 3 has the most experience, the prize is form 15, Susanoomon.
                elseif local_0 == 1 or local_0 == 3 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(443, 1)
                    if be:SYSisGetShinkaDigimon(0, 15) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25230)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 15)
                    elseif be:SYSisGetShinkaDigimon(0, 15) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25226)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 10000)
                    end
                end
            -- With two players the form goes to player 1 and 10000 Bit to player 2; if player 1 has it already, both
            -- get the money.
            elseif be:SYSgetPlayerNinzu() >= 2 then
                if local_0 == 0 or local_0 == 2 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(443, 1)
                    if be:SYSisGetShinkaDigimon(0, 11) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25231)
                        funcOneMessage(mswk25228)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 11)
                        be:SYSctlBit("ADD", 1, 10000)
                    elseif be:SYSisGetShinkaDigimon(0, 11) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25226)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 10000)
                        be:SYSctlBit("ADD", 1, 10000)
                    end
                elseif local_0 == 1 or local_0 == 3 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(417, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(443, 1)
                    if be:SYSisGetShinkaDigimon(0, 15) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25232)
                        funcOneMessage(mswk25228)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 15)
                        be:SYSctlBit("ADD", 1, 10000)
                    elseif be:SYSisGetShinkaDigimon(0, 15) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25226)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 10000)
                        be:SYSctlBit("ADD", 1, 10000)
                    end
                end
            end
        -- Flag 569 is on: 10000 Bit for each, no form, and the done flag is not set here.
        elseif be:FLGisOn(569) == 1 then
            be:FLGset(415, 0)
            be:FLGset(416, 0)
            be:FLGset(417, 0)
            be:FLGset(419, 0)
            be:FLGset(420, 0)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25226)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            be:SYSctlBit("ADD", 0, 10000)
            be:SYSctlBit("ADD", 1, 10000)
        end
    -- Very hard, flag 565: a board (equipment) that suits player 1's present Digimon.
    elseif be:FLGisOn(565) == 1 then
        -- Flag 570 means the board has been given; it is set below, so that later only money is paid.
        if be:FLGisOn(570) == 0 then
            -- Player 1's equipment folder is full: the Digi-Elf only speaks two pages and nothing is given.
            if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
                -- What g_IFLG11 stands for is not known from this script.
                g_IFLG11 = 0
                if be:SYSgetPlayerNinzu() == 1 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 4)
                    funcOneMessage(mswk25204)
                    funcOneMessage(mswk25205)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 4)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    -- Puts the quest back as it was before this talk, in its middle part, so that the reward is not
                    -- lost.
                    be:FLGset(409, 1)
                    be:FLGset(379, 1)
                    be:FLGset(387, 1)
                    be:FLGset(571, 1)
                    -- Flag 418 is set by this quest giver's talk, n_digilfm_04.lua; in this stage start.lua asks for
                    -- it.
                    be:FLGset(418, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 4)
                    funcOneMessage(mswk25206)
                    funcOneMessage(mswk25207)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 4)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:FLGset(409, 1)
                    be:FLGset(379, 1)
                    be:FLGset(387, 1)
                    be:FLGset(571, 1)
                    be:FLGset(418, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                end
            -- There is room in the folder: the board is given and flags 570 and 443 are set.
            elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
                be:FLGset(415, 0)
                be:FLGset(416, 0)
                be:FLGset(417, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                be:FLGset(570, 1)
                be:FLGset(443, 1)
                if be:SYSgetPlayerNinzu() == 1 then
                    -- The model player 1 has now, not the most experienced form, decides which board he gets.
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                        -- Row 29 of the table armor2 is the Rack Board; 256 is the revision, 0 the sockets.
                        be:SYSctlDeviceFolder("SET", 0, "armor2", 29, 256, 0)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25233)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                        -- Row 32 is the EXP Board.
                        be:SYSctlDeviceFolder("SET", 0, "armor2", 32, 256, 0)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25234)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_weregaru" then
                        -- Row 23 is the Guard Board.
                        be:SYSctlDeviceFolder("SET", 0, "armor2", 23, 256, 0)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25235)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        -- Row 38 is the Mana Board.
                        be:SYSctlDeviceFolder("SET", 0, "armor2", 38, 256, 0)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25236)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        -- Row 41 is the Resist Board.
                        be:SYSctlDeviceFolder("SET", 0, "armor2", 41, 256, 0)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25237)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        -- Row 35 is the V BIT Board.
                        be:SYSctlDeviceFolder("SET", 0, "armor2", 35, 256, 0)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25238)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                -- With two players player 1 gets the same boards by his Digimon, and player 2 gets 15000 Bit.
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                        be:SYSctlDeviceFolder("SET", 0, "armor2", 29, 256, 0)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25239)
                        funcOneMessage(mswk25227)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                        be:SYSctlDeviceFolder("SET", 0, "armor2", 32, 256, 0)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25240)
                        funcOneMessage(mswk25227)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_weregaru" then
                        be:SYSctlDeviceFolder("SET", 0, "armor2", 23, 256, 0)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25241)
                        funcOneMessage(mswk25227)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        be:SYSctlDeviceFolder("SET", 0, "armor2", 38, 256, 0)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25242)
                        funcOneMessage(mswk25227)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "armor2", 41, 256, 0)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25243)
                        funcOneMessage(mswk25227)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "armor2", 35, 256, 0)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25244)
                        funcOneMessage(mswk25227)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                end
            end
        -- The board was given earlier (flag 570): 15000 Bit for each instead.
        elseif be:FLGisOn(570) == 1 then
            be:SYSctlBit("ADD", 0, 15000)
            be:SYSctlBit("ADD", 1, 15000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25225)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        end
    -- The two lower grades on very hard give money only: 5000 Bit with flag 564, 2000 with flag 563.
    elseif be:FLGisOn(564) == 1 then
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(443, 1)
        be:SYSctlBit("ADD", 0, 5000)
        be:SYSctlBit("ADD", 1, 5000)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25224)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    elseif be:FLGisOn(563) == 1 then
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(443, 1)
        be:SYSctlBit("ADD", 0, 2000)
        be:SYSctlBit("ADD", 1, 2000)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25223)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 4)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    end
end
-- Starts the scene put together above. Flags, money and equipment were already changed while the list was being made.
be:DMrun()
