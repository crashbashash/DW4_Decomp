-- treasure03.lua
-- Ends the quest Forbidden Shrine at the Digi-Elf who gave it and rewards player 1 with Bits, a core (armor) or a new
-- Digimon form, by difficulty and by counter 0, which holds the quest's clock or points (steps at 420 and 600). Marks
-- the quest done for the difficulty in flag 428, 435 or 442. If a core is due but the equipment folder is full, the
-- quest is put back under way so that the reward can be fetched later.
mswk25176 = "TALKFONT02/font00/I<278>"
mswk25177 = "TALKFONT02/font00/I<343>"
mswk25178 = "TALKFONT01/font00/I<280>"
mswk25179 = "TALKFONT01/font00/I<281>"
mswk25180 = "TALKFONT01/font00/I<325>"
mswk25181 = "TALKFONT01/font00/I<372>"
mswk25182 = "TALKFONT01/font00/I<373>"
mswk25183 = "TALKFONT01/font00/I<374>"
mswk25184 = "TALKFONT01/font00/I<281>"
mswk25185 = "TALKFONT01/font00/I<282>"
mswk25186 = "TALKFONT01/font00/I<309>"
mswk25187 = "TALKFONT01/font00/I<374>"
mswk25188 = "TALKFONT01/font00/I<372>"
mswk25189 = "TALKFONT01/font00/I<373>"
mswk25190 = "TALKFONT01/font00/I<361>"
mswk25191 = "TALKFONT01/font00/I<360>"
mswk25192 = "TALKFONT01/font00/I<359>"
mswk25193 = "TALKFONT01/font00/I<358>"
mswk25194 = "TALKFONT01/font00/I<325>"
mswk25195 = "TALKFONT01/font00/I<309>"
mswk25196 = "TALKFONT01/font00/I<310>"
mswk25197 = "TALKFONT01/font00/I<326>"
mswk25198 = "TALKFONT01/font00/I<375>"
mswk25199 = "TALKFONT01/font00/I<376>"
mswk25200 = "TALKFONT01/font00/I<377>"
mswk25201 = "TALKFONT01/font00/I<378>"
mswk25202 = "TALKFONT01/font00/I<379>"
local local_0 = 0
local local_1 = 0
local local_2
-- Finds which of player 1's first four forms (0 to 3) has the most experience; it later decides which new form he
-- gets. A form he does not have answers -1.
for species = 0, 3 do
    local local_6 = be:SYSctlShinka("GETEXP", 0, species)
    if local_6 > local_1 then
        local_0 = species
        local_1 = local_6
    end
end
-- Quest over: clears 409, 571 and 424 (a quest is in progress), 378 (Forbidden Shrine under way) and 386 (middle of
-- this quest).
be:FLGset(409, 0)
be:FLGset(378, 0)
be:FLGset(386, 0)
be:FLGset(571, 0)
be:FLGset(424, 0)
-- The lobby device g_cytrerp2 works again; it is off while flag 424 (quest in progress) is on.
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
funcCloseMessage("talk", "n_digilfm", "デジルフ", 3, "noturn")
-- Normal difficulty: a core the first time at 600 or more, otherwise 2000, 500 or 100 Bits.
if be:SYSgetDifficulty() == 0 then
    if be:COUNTERget(0) >= 600 then
        -- Flag 557: the core for normal difficulty has already been given. Only the first time brings it, later 2000
        -- Bits.
        if be:FLGisOn(557) == 0 then
            -- Is player 1's equipment folder full? Then he gets two lines of talk and no reward yet.
            if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
                g_IFLG10 = 0
                funcOpenMessage("talk", "n_digilfm", "デジルフ", 3)
                funcOneMessage(mswk25176)
                funcOneMessage(mswk25177)
                funcCloseMessage("talk", "n_digilfm", "デジルフ", 3)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                -- Puts the quest back to its middle, as before this talk, and switches the lobby device off again.
                be:FLGset(409, 1)
                be:FLGset(378, 1)
                be:FLGset(386, 1)
                be:FLGset(571, 1)
                -- Flag 417 is set in the talk of this quest's Digi-Elf (n_digilfm_03); in this stage start.lua asks
                -- for it.
                be:FLGset(417, 0)
                be:FLGset(424, 1)
                be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
            elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
                -- Clears flags 415, 416 and 418 to 420, the like flags of the quest board. 417, that of this quest's
                -- giver, stays. In this stage start.lua asks for 415.
                be:FLGset(415, 0)
                be:FLGset(416, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                be:FLGset(557, 1)
                -- Flag 428: Forbidden Shrine done on normal. start.lua then sets flag 928.
                be:FLGset(428, 1)
                -- The core depends on the form player 1 has now. This group of forms gets the Brave Core.
                if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" or be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                    -- Row 2 of the table armor1, revision 17, 1 socket.
                    be:SYSctlDeviceFolder("SET", 0, "armor1", 2, 17, 1)
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                    funcOpenMessage("mess")
                    funcOneMessage(mswk25181)
                    funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    -- After the reward jingle QS_DOIT the lobby's own sounds start again.
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                -- These forms get the Cipher Core.
                elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" or be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                    be:SYSctlDeviceFolder("SET", 0, "armor1", 11, 17, 1)
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                    funcOpenMessage("mess")
                    funcOneMessage(mswk25182)
                    funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                -- The remaining forms get the Element Core.
                elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                    be:SYSctlDeviceFolder("SET", 0, "armor1", 20, 17, 1)
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                    funcOpenMessage("mess")
                    funcOneMessage(mswk25183)
                    funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                end
            end
        elseif be:FLGisOn(557) == 1 then
            be:SYSctlBit("ADD", 0, 2000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25180)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        end
    elseif be:COUNTERget(0) >= 420 then
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(428, 1)
        be:SYSctlBit("ADD", 0, 500)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25179)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    else
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(428, 1)
        be:SYSctlBit("ADD", 0, 100)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25178)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    end
-- Hard difficulty: at 600 or more a core, a new form or 5000 Bits; below that 1500 or 500 Bits.
elseif be:SYSgetDifficulty() == 1 then
    if be:COUNTERget(0) >= 600 then
        -- Flag 562 chooses the kind of best reward: on hard a core when it is on, a new form when it is off. Who sets
        -- it is not shown in this stage.
        if be:FLGisOn(562) == 1 then
            -- Flag 558: the core for hard has already been given; after that 5000 Bits.
            if be:FLGisOn(558) == 0 then
                if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
                    g_IFLG10 = 0
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 3)
                    funcOneMessage(mswk25176)
                    funcOneMessage(mswk25177)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 3)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:FLGset(409, 1)
                    be:FLGset(378, 1)
                    be:FLGset(386, 1)
                    be:FLGset(571, 1)
                    be:FLGset(417, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(558, 1)
                    -- Flag 435: Forbidden Shrine done on hard. start.lua then sets flag 929.
                    be:FLGset(435, 1)
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" or be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        -- The same three cores as on normal, but with revision 48 and 2 sockets.
                        be:SYSctlDeviceFolder("SET", 0, "armor1", 2, 48, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25188)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" or be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "armor1", 11, 48, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25189)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "armor1", 20, 48, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25187)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                end
            elseif be:FLGisOn(558) == 1 then
                be:FLGset(415, 0)
                be:FLGset(416, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                be:SYSctlBit("ADD", 0, 5000)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25186)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            end
        elseif be:FLGisOn(562) == 0 then
            -- While flag 559 is off a new form is given, else 5000 Bits. It is not set here; who sets it is not
            -- known.
            if be:FLGisOn(559) == 0 then
                -- Most experience in form 0 brings form 4, 1 brings 5, 2 brings 7, 3 brings 6. Whoever has the new
                -- form already gets 5000 Bits.
                if local_0 == 0 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(435, 1)
                    if be:SYSisGetShinkaDigimon(0, 4) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25190)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 4)
                    elseif be:SYSisGetShinkaDigimon(0, 4) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25186)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 5000)
                    end
                elseif local_0 == 1 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(435, 1)
                    if be:SYSisGetShinkaDigimon(0, 5) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25191)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 5)
                    elseif be:SYSisGetShinkaDigimon(0, 5) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25186)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 5000)
                    end
                elseif local_0 == 2 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(435, 1)
                    if be:SYSisGetShinkaDigimon(0, 7) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25192)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 7)
                    elseif be:SYSisGetShinkaDigimon(0, 7) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25186)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 5000)
                    end
                elseif local_0 == 3 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(435, 1)
                    if be:SYSisGetShinkaDigimon(0, 6) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25193)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 6)
                    elseif be:SYSisGetShinkaDigimon(0, 6) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25186)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 5000)
                    end
                end
            elseif be:FLGisOn(559) == 1 then
                be:FLGset(415, 0)
                be:FLGset(416, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                be:SYSctlBit("ADD", 0, 5000)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25186)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            end
        end
    elseif be:COUNTERget(0) >= 420 then
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(435, 1)
        be:SYSctlBit("ADD", 0, 1500)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25185)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    else
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(435, 1)
        be:SYSctlBit("ADD", 0, 500)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25184)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    end
-- Very hard: at 600 or more a new form, a stronger core or 10000 to 15000 Bits; below that 5000 or 2000 Bits.
elseif be:SYSgetDifficulty() == 2 then
    if be:COUNTERget(0) >= 600 then
        -- Here it is the other way round than on hard: flag 562 on brings a new form, off brings a core.
        if be:FLGisOn(562) == 1 then
            -- While flag 560 is off a new form is given, else 10000 Bits. It is not set here; who sets it is not
            -- known.
            if be:FLGisOn(560) == 0 then
                -- Most experience in form 0 or 2 brings Susanoomon (form 15); whoever has it already gets 10000 Bits.
                if local_0 == 0 or local_0 == 2 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    -- Flag 442: Forbidden Shrine done on very hard. start.lua then sets flag 930.
                    be:FLGset(442, 1)
                    if be:SYSisGetShinkaDigimon(0, 15) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25198)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 15)
                    elseif be:SYSisGetShinkaDigimon(0, 15) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25196)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 10000)
                    end
                -- Most experience in form 1 or 3 brings ImperialDramon FM (form 11), or 10000 Bits instead.
                elseif local_0 == 1 or local_0 == 3 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(442, 1)
                    if be:SYSisGetShinkaDigimon(0, 11) == 0 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25199)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlShinka("SETSHINKA", 0, 11)
                    elseif be:SYSisGetShinkaDigimon(0, 11) == 1 then
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25196)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:SYSctlBit("ADD", 0, 10000)
                    end
                end
            elseif be:FLGisOn(560) == 1 then
                be:FLGset(415, 0)
                be:FLGset(416, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                be:SYSctlBit("ADD", 0, 10000)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25196)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            end
        elseif be:FLGisOn(562) == 0 then
            -- Flag 561: the core for very hard has already been given; after that 15000 Bits.
            if be:FLGisOn(561) == 0 then
                if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
                    g_IFLG10 = 0
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 3)
                    funcOneMessage(mswk25176)
                    funcOneMessage(mswk25177)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 3)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:FLGset(409, 1)
                    be:FLGset(378, 1)
                    be:FLGset(386, 1)
                    be:FLGset(571, 1)
                    be:FLGset(417, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
                    be:FLGset(415, 0)
                    be:FLGset(416, 0)
                    be:FLGset(418, 0)
                    be:FLGset(419, 0)
                    be:FLGset(420, 0)
                    be:FLGset(561, 1)
                    be:FLGset(442, 1)
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" or be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        -- Better cores than before, with revision 108 and 3 sockets: Aegis Core here, then Astral
                        -- Core and Spirit Core.
                        be:SYSctlDeviceFolder("SET", 0, "armor1", 5, 108, 3)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25200)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" or be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "armor1", 14, 108, 3)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25201)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "armor1", 23, 108, 3)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25202)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                end
            elseif be:FLGisOn(561) == 1 then
                be:FLGset(415, 0)
                be:FLGset(416, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                be:SYSctlBit("ADD", 0, 15000)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25197)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            end
        end
    elseif be:COUNTERget(0) >= 420 then
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(442, 1)
        be:SYSctlBit("ADD", 0, 5000)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25195)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    else
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(442, 1)
        be:SYSctlBit("ADD", 0, 2000)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25194)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    end
end
-- Starts the scene put together above: the talk, the jingle and the message about the reward.
be:DMrun()
