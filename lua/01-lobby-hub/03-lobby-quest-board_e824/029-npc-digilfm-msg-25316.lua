-- treasure07.lua
-- Reward for the quest Item Road, run from the talk with Digi-Elf n_digilfm 9. Player 1 gets a new digivolution,
-- chosen by which of the four starting species has the most experience, or on very hard an armor chosen by his
-- present Digimon. The quest is then marked as done for this difficulty, even if he already had the digivolution;
-- only a full device folder on very hard puts it off.
mswk25316 = "TALKFONT02/font00/I<633>"
mswk25317 = "TALKFONT02/font00/I<634>"
mswk25318 = "TALKFONT02/font00/I<635>"
mswk25319 = "TALKFONT01/font00/I<636>"
mswk25320 = "TALKFONT01/font00/I<637>"
mswk25321 = "TALKFONT01/font00/I<638>"
mswk25322 = "TALKFONT01/font00/I<639>"
mswk25323 = "TALKFONT01/font00/I<640>"
mswk25324 = "TALKFONT01/font00/I<641>"
mswk25325 = "TALKFONT01/font00/I<642>"
mswk25326 = "TALKFONT01/font00/I<643>"
mswk25327 = "TALKFONT01/font00/I<644>"
mswk25328 = "TALKFONT01/font00/I<645>"
mswk25329 = "TALKFONT01/font00/I<646>"
mswk25330 = "TALKFONT01/font00/I<647>"
mswk25331 = "TALKFONT01/font00/I<648>"
mswk25332 = "TALKFONT01/font00/I<649>"
mswk25333 = "TALKFONT01/font00/I<650>"
mswk25334 = "TALKFONT01/font00/I<651>"
mswk25335 = "TALKFONT01/font00/I<652>"
mswk25336 = "TALKFONT01/font00/I<653>"
mswk25337 = "TALKFONT01/font00/I<654>"
mswk25338 = "TALKFONT01/font00/I<655>"
mswk25339 = "TALKFONT02/font00/I<656>"
mswk25340 = "TALKFONT02/font00/I<657>"
-- local_0: the species (0 to 3) with the most experience so far; local_1: that experience.
local local_0 = 0
local local_1 = 0
local local_2
for species = 0, 3 do
    -- Player 1's experience in this form; -1 if he does not have it. On a tie the lower number wins.
    local local_6 = be:SYSctlShinka("GETEXP", 0, species)
    if local_6 > local_1 then
        local_0 = species
        local_1 = local_6
    end
end
funcCloseMessage("talk", "n_digilfm", "デジルフ", 9, "noturn")
if be:SYSgetDifficulty() == 0 then
    -- Flag 475: reward given on normal. While it is off, n_digilfm_09.lua runs this reward script.
    be:FLGset(475, 1)
    -- Flag 432: Item Road done on normal. start.lua and n_digilfm_10.lua copy it to flag 928, for the Digi-Elf who
    -- asks for all seven quests.
    be:FLGset(432, 1)
    if local_0 == 0 then
        -- Form 5 is HerculesKabuterimon, the reward for species 0. Given only if player 1 does not have it yet.
        if be:SYSisGetShinkaDigimon(0, 5) == 0 then
            -- Playing alone or in a party differs only in the message: in a party it says that the team leader got
            -- the reward.
            if be:SYSgetPlayerNinzu() == 1 then
                be:SYSctlShinka("SETSHINKA", 0, 5)
                -- The reward jingle; the lobby's own sounds are started again after the message.
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25319)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                -- Shows the players' displays again, which were hidden for the talk.
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlShinka("SETSHINKA", 0, 5)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25323)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSisGetShinkaDigimon(0, 5) == 1 then
            -- He already has this form: the Digi-Elf only apologizes, and there is no other reward.
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 9)
            funcOneMessage(mswk25339)
            funcOneMessage(mswk25340)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 9)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    elseif local_0 == 1 then
        -- Form 4 is WereGarurumon, the reward for species 1.
        if be:SYSisGetShinkaDigimon(0, 4) == 0 then
            if be:SYSgetPlayerNinzu() == 1 then
                be:SYSctlShinka("SETSHINKA", 0, 4)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25320)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlShinka("SETSHINKA", 0, 4)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25324)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSisGetShinkaDigimon(0, 4) == 1 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 9)
            funcOneMessage(mswk25339)
            funcOneMessage(mswk25340)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 9)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    elseif local_0 == 2 then
        -- Form 6 is WarGreymon, the reward for species 2.
        if be:SYSisGetShinkaDigimon(0, 6) == 0 then
            if be:SYSgetPlayerNinzu() == 1 then
                be:SYSctlShinka("SETSHINKA", 0, 6)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25321)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlShinka("SETSHINKA", 0, 6)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25325)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSisGetShinkaDigimon(0, 6) == 1 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 9)
            funcOneMessage(mswk25339)
            funcOneMessage(mswk25340)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 9)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    elseif local_0 == 3 then
        -- Form 7 is ClavisAngemon, the reward for species 3.
        if be:SYSisGetShinkaDigimon(0, 7) == 0 then
            if be:SYSgetPlayerNinzu() == 1 then
                be:SYSctlShinka("SETSHINKA", 0, 7)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25322)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlShinka("SETSHINKA", 0, 7)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25326)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSisGetShinkaDigimon(0, 7) == 1 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 9)
            funcOneMessage(mswk25339)
            funcOneMessage(mswk25340)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 9)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    end
elseif be:SYSgetDifficulty() == 1 then
    -- Flag 477: reward given on hard. n_digilfm_09.lua, the talk with this Digi-Elf, asks for it.
    be:FLGset(477, 1)
    -- Flag 439: Item Road done on hard; copied to flag 929 in the same way.
    be:FLGset(439, 1)
    -- On hard there are only three rewards, so species 0 and 3 share one. Why these two is not known.
    if local_0 == 0 or local_0 == 3 then
        -- Form 8 is Beelzemon BM.
        if be:SYSisGetShinkaDigimon(0, 8) == 0 then
            if be:SYSgetPlayerNinzu() == 1 then
                be:SYSctlShinka("SETSHINKA", 0, 8)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25327)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlShinka("SETSHINKA", 0, 8)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25330)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSisGetShinkaDigimon(0, 8) == 1 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 9)
            funcOneMessage(mswk25339)
            funcOneMessage(mswk25340)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 9)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    elseif local_0 == 1 then
        -- Form 13 is MetalGarurumon, the reward for species 1 on hard.
        if be:SYSisGetShinkaDigimon(0, 13) == 0 then
            if be:SYSgetPlayerNinzu() == 1 then
                be:SYSctlShinka("SETSHINKA", 0, 13)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25328)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlShinka("SETSHINKA", 0, 13)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25331)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSisGetShinkaDigimon(0, 13) == 1 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 9)
            funcOneMessage(mswk25339)
            funcOneMessage(mswk25340)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 9)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    elseif local_0 == 2 then
        -- Form 9 is Alphamon, the reward for species 2 on hard.
        if be:SYSisGetShinkaDigimon(0, 9) == 0 then
            if be:SYSgetPlayerNinzu() == 1 then
                be:SYSctlShinka("SETSHINKA", 0, 9)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25329)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlShinka("SETSHINKA", 0, 9)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25332)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSisGetShinkaDigimon(0, 9) == 1 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 9)
            funcOneMessage(mswk25339)
            funcOneMessage(mswk25340)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 9)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    end
elseif be:SYSgetDifficulty() == 2 then
    -- Very hard gives an armor, so player 1's device folder must have room.
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        -- Flag 479: reward given on very hard. n_digilfm_09.lua, the talk with this Digi-Elf, asks for it.
        be:FLGset(479, 1)
        -- Flag 446: Item Road done on very hard; copied to flag 930 in the same way.
        be:FLGset(446, 1)
        -- Here the Digimon played now counts, not the experience. The three lists cover all 16 forms; why they are
        -- grouped so is not known.
        if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" or be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
            if be:SYSgetPlayerNinzu() == 1 then
                -- Row 25 of the table armor1 is Divine Core beta; 150 is its revision, 5 its number of sockets.
                be:SYSctlDeviceFolder("SET", 0, "armor1", 25, 150, 5)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25333)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlDeviceFolder("SET", 0, "armor1", 25, 150, 5)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25336)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" or be:SYSgetPlayerName(0) == "p_impdrapm" then
            if be:SYSgetPlayerNinzu() == 1 then
                -- Row 7 of armor1 is Vulture Core beta, with the same revision and sockets.
                be:SYSctlDeviceFolder("SET", 0, "armor1", 7, 150, 5)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25334)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlDeviceFolder("SET", 0, "armor1", 7, 150, 5)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25337)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" or be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
            if be:SYSgetPlayerNinzu() == 1 then
                -- Row 16 of armor1 is Wizard Core beta, with the same revision and sockets.
                be:SYSctlDeviceFolder("SET", 0, "armor1", 16, 150, 5)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25335)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlDeviceFolder("SET", 0, "armor1", 16, 150, 5)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25338)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        end
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        -- Folder full: the Digi-Elf says so and gives nothing. No flag is set, so the reward is not lost.
        if be:SYSgetPlayerNinzu() == 1 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 9)
            funcOneMessage(mswk25316)
            funcOneMessage(mswk25317)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 9)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        elseif be:SYSgetPlayerNinzu() >= 2 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 9)
            funcOneMessage(mswk25318)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 9)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    end
end
