-- treasure07.lua
-- Digi-Elf n_digilfm 9 rewards player 1 once per difficulty: a new digivolution chosen by the species with the most
-- experience, or on very hard an armor. Sets flag 432, 439 or 446 (quest done: Item Road) and 475, 477 or 479; a full
-- folder on very hard gets only a talk.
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
local local_0 = 0
local local_1 = 0
local local_2
for species = 0, 3 do
    local local_6 = be:SYSctlShinka("GETEXP", 0, species)
    if local_6 > local_1 then
        local_0 = species
        local_1 = local_6
    end
end
funcCloseMessage("talk", "n_digilfm", "デジルフ", 9, "noturn")
if be:SYSgetDifficulty() == 0 then
    be:FLGset(475, 1)
    be:FLGset(432, 1)
    if local_0 == 0 then
        if be:SYSisGetShinkaDigimon(0, 5) == 0 then
            if be:SYSgetPlayerNinzu() == 1 then
                be:SYSctlShinka("SETSHINKA", 0, 5)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25319)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 9)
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
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 9)
            funcOneMessage(mswk25339)
            funcOneMessage(mswk25340)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 9)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    elseif local_0 == 1 then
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
    be:FLGset(477, 1)
    be:FLGset(439, 1)
    if local_0 == 0 or local_0 == 3 then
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
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(479, 1)
        be:FLGset(446, 1)
        if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" or be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
            if be:SYSgetPlayerNinzu() == 1 then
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
