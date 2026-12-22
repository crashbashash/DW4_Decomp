-- treasure06.lua
-- Ends the quest Dungeon of Doom with the Digi-Elf: if player 1 holds the difficulty's special weapon, he gets a
-- weapon (normal) or a new digivolution (hard, very hard), once. Sets flag 431, 438 or 445 (quest done, by
-- difficulty), but not if his folder is full on normal.
mswk25290 = "TALKFONT02/font00/I<607>"
mswk25291 = "TALKFONT02/font00/I<608>"
mswk25292 = "TALKFONT02/font00/I<609>"
mswk25293 = "TALKFONT02/font00/I<610>"
mswk25294 = "TALKFONT02/font00/I<611>"
mswk25295 = "TALKFONT02/font00/I<612>"
mswk25296 = "TALKFONT02/font00/I<613>"
mswk25297 = "TALKFONT01/font00/I<614>"
mswk25298 = "TALKFONT01/font00/I<615>"
mswk25299 = "TALKFONT01/font00/I<616>"
mswk25300 = "TALKFONT01/font00/I<617>"
mswk25301 = "TALKFONT01/font00/I<618>"
mswk25302 = "TALKFONT01/font00/I<619>"
mswk25303 = "TALKFONT01/font00/I<620>"
mswk25304 = "TALKFONT01/font00/I<621>"
mswk25305 = "TALKFONT01/font00/I<622>"
mswk25306 = "TALKFONT01/font00/I<623>"
mswk25307 = "TALKFONT01/font00/I<624>"
mswk25308 = "TALKFONT01/font00/I<625>"
mswk25309 = "TALKFONT01/font00/I<626>"
mswk25310 = "TALKFONT01/font00/I<627>"
mswk25311 = "TALKFONT01/font00/I<628>"
mswk25312 = "TALKFONT01/font00/I<629>"
mswk25313 = "TALKFONT01/font00/I<630>"
mswk25314 = "TALKFONT01/font00/I<631>"
mswk25315 = "TALKFONT02/font00/I<632>"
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
be:FLGset(409, 0)
be:FLGset(381, 0)
be:FLGset(389, 0)
be:FLGset(424, 0)
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
if be:SYSgetDifficulty() == 0 then
    if be:FLGisOn(595) == 1 then
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        if be:SYSctlDeviceFolder("IS", 0, "weapon", 200, 0, 0) == 0 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
            funcOneMessage(mswk25290)
            funcOneMessage(mswk25291)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 200, 0, 0) == 1 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
            funcOneMessage(mswk25315)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    elseif be:FLGisOn(595) == 0 then
        if be:SYSctlDeviceFolder("IS", 0, "weapon", 200, 0, 0) == 0 then
            be:FLGset(415, 0)
            be:FLGset(416, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(431, 1)
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
            funcOneMessage(mswk25290)
            funcOneMessage(mswk25291)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 200, 0, 0) == 1 then
            if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
                be:FLGset(415, 0)
                be:FLGset(416, 0)
                be:FLGset(417, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(595, 1)
                be:FLGset(431, 1)
                if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                    if be:SYSgetPlayerNinzu() == 1 then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 103, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25297)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    elseif be:SYSgetPlayerNinzu() >= 2 then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 103, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25303)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    end
                elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                    if be:SYSgetPlayerNinzu() == 1 then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 128, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25298)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    elseif be:SYSgetPlayerNinzu() >= 2 then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 128, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25304)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    end
                elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                    if be:SYSgetPlayerNinzu() == 1 then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 153, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25299)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    elseif be:SYSgetPlayerNinzu() >= 2 then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 153, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25305)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    end
                elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" then
                    if be:SYSgetPlayerNinzu() == 1 then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 228, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25300)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    elseif be:SYSgetPlayerNinzu() >= 2 then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 228, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25306)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    end
                elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                    if be:SYSgetPlayerNinzu() == 1 then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 203, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25301)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    elseif be:SYSgetPlayerNinzu() >= 2 then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 203, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25307)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    end
                elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                    if be:SYSgetPlayerNinzu() == 1 then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 178, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25302)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    elseif be:SYSgetPlayerNinzu() >= 2 then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 178, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25308)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    end
                end
            elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
                be:FLGset(409, 1)
                be:FLGset(381, 1)
                be:FLGset(389, 1)
                g_IFLG13 = 0
                be:FLGset(420, 0)
                be:FLGset(424, 1)
                be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
                if be:SYSgetPlayerNinzu() == 1 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                    funcOneMessage(mswk25292)
                    funcOneMessage(mswk25293)
                    funcOneMessage(mswk25294)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                    funcOneMessage(mswk25295)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:DMrun()
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                    funcOneMessage(mswk25292)
                    funcOneMessage(mswk25293)
                    funcOneMessage(mswk25294)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                    funcOneMessage(mswk25296)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:DMrun()
                end
            end
        end
    end
elseif be:SYSgetDifficulty() == 1 then
    if be:FLGisOn(596) == 1 then
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        if be:SYSctlDeviceFolder("IS", 0, "weapon", 208, 0, 0) == 0 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
            funcOneMessage(mswk25290)
            funcOneMessage(mswk25291)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 208, 0, 0) == 1 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
            funcOneMessage(mswk25315)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    elseif be:FLGisOn(596) == 0 then
        if be:SYSctlDeviceFolder("IS", 0, "weapon", 208, 0, 0) == 0 then
            be:FLGset(415, 0)
            be:FLGset(416, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(438, 1)
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
            funcOneMessage(mswk25290)
            funcOneMessage(mswk25291)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 208, 0, 0) == 1 then
            be:FLGset(415, 0)
            be:FLGset(416, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(438, 1)
            if local_0 == 0 or local_0 == 2 then
                if be:SYSisGetShinkaDigimon(0, 13) == 1 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                    funcOneMessage(mswk25290)
                    funcOneMessage(mswk25291)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:DMrun()
                elseif be:SYSisGetShinkaDigimon(0, 13) == 0 then
                    if be:SYSgetPlayerNinzu() == 1 then
                        be:SYSctlShinka("SETSHINKA", 0, 13)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25309)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    elseif be:SYSgetPlayerNinzu() >= 2 then
                        be:SYSctlShinka("SETSHINKA", 0, 13)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25311)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    end
                end
            elseif local_0 == 1 or local_0 == 3 then
                if be:SYSisGetShinkaDigimon(0, 9) == 1 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                    funcOneMessage(mswk25290)
                    funcOneMessage(mswk25291)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:DMrun()
                elseif be:SYSisGetShinkaDigimon(0, 9) == 0 then
                    if be:SYSgetPlayerNinzu() == 1 then
                        be:SYSctlShinka("SETSHINKA", 0, 9)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25310)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    elseif be:SYSgetPlayerNinzu() >= 2 then
                        be:SYSctlShinka("SETSHINKA", 0, 9)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25312)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    end
                end
            end
        end
    end
elseif be:SYSgetDifficulty() == 2 then
    if be:FLGisOn(597) == 1 then
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        if be:SYSctlDeviceFolder("IS", 0, "weapon", 212, 0, 0) == 0 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
            funcOneMessage(mswk25290)
            funcOneMessage(mswk25291)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 212, 0, 0) == 1 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
            funcOneMessage(mswk25315)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    elseif be:FLGisOn(597) == 0 then
        if be:SYSctlDeviceFolder("IS", 0, "weapon", 212, 0, 0) == 0 then
            be:FLGset(415, 0)
            be:FLGset(416, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(445, 1)
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
            funcOneMessage(mswk25290)
            funcOneMessage(mswk25291)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 212, 0, 0) == 1 then
            be:FLGset(415, 0)
            be:FLGset(416, 0)
            be:FLGset(417, 0)
            be:FLGset(418, 0)
            be:FLGset(419, 0)
            be:FLGset(445, 1)
            if be:SYSisGetShinkaDigimon(0, 14) == 1 then
                funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                funcOneMessage(mswk25290)
                funcOneMessage(mswk25291)
                funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMrun()
            elseif be:SYSisGetShinkaDigimon(0, 14) == 0 then
                if be:SYSgetPlayerNinzu() == 1 then
                    be:SYSctlShinka("SETSHINKA", 0, 14)
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                    funcOneMessage(mswk25292)
                    funcOneMessage(mswk25293)
                    funcOneMessage(mswk25294)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                    funcOpenMessage("mess")
                    funcOneMessage(mswk25313)
                    funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    be:DMrun()
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    be:SYSctlShinka("SETSHINKA", 0, 14)
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                    funcOneMessage(mswk25292)
                    funcOneMessage(mswk25293)
                    funcOneMessage(mswk25294)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                    funcOpenMessage("mess")
                    funcOneMessage(mswk25314)
                    funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                    be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    be:DMrun()
                end
            end
        end
    end
end
