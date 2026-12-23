-- treasure06.lua
-- Ends the quest Dungeon of Doom in the talk with Digi-Elf copy 8. If player 1 holds the weapon the Digi-Elf wants to
-- see (a different one per difficulty), he gets a weapon on normal or a new digivolution on hard and very hard, and
-- keeps the one he showed. Flag 431, 438 or 445 (quest done, by difficulty) is set even if he comes without it; only
-- a full folder on normal leaves the quest open.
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
-- Finds which of the forms 0 to 3 player 1 has the most experience with (local_0). Only the reward on hard depends on
-- it.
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
-- The quest is over: 409 (a quest is in progress), 381 (Dungeon of Doom under way), 389 (its middle) and 424 (quest
-- marker) go off.
be:FLGset(409, 0)
be:FLGset(381, 0)
be:FLGset(389, 0)
be:FLGset(424, 0)
-- Starts the device g_cytrerp2 of the lobby. What it is for is not shown here.
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
if be:SYSgetDifficulty() == 0 then
    -- Normal. Flag 595: the reward was already given on this difficulty; then there are only words, no second reward.
    if be:FLGisOn(595) == 1 then
        -- Clears flags 415 to 419 (quest board completion sub-flags). The end of the quest Trader Hall clears them
        -- too; no script of this stage asks for them.
        be:FLGset(415, 0)
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        -- Weapon 200 is the treasure to show on normal, 208 on hard, 212 on very hard. Without it the Digi-Elf is
        -- disappointed.
        if be:SYSctlDeviceFolder("IS", 0, "weapon", 200, 0, 0) == 0 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
            funcOneMessage(mswk25290)
            funcOneMessage(mswk25291)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        -- He brings the treasure again after the reward: the Digi-Elf only admires it.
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
            -- The quest counts as done on normal although he came without the treasure. start.lua and
            -- n_digilfm_10.lua ask for this flag.
            be:FLGset(431, 1)
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
            funcOneMessage(mswk25290)
            funcOneMessage(mswk25291)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 200, 0, 0) == 1 then
            -- He has the treasure: is there room in his device folder for the reward?
            if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
                be:FLGset(415, 0)
                be:FLGset(416, 0)
                be:FLGset(417, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                -- Remembers that the reward was given, so that it is not given again; 431 is the quest done on
                -- normal.
                be:FLGset(595, 1)
                be:FLGset(431, 1)
                -- The weapon depends on the Digimon player 1 is at the moment. This group gets the Dbl Axe.
                if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                    if be:SYSgetPlayerNinzu() == 1 then
                        -- Row 103 of the weapon table, revision 32, with 3 sockets. The other groups get another row
                        -- with the same two values.
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 103, 32, 3)
                        funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
                        funcOneMessage(mswk25292)
                        funcOneMessage(mswk25293)
                        funcOneMessage(mswk25294)
                        funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
                        -- The jingle for the reward; the lobby's own sounds come back three seconds after the
                        -- message.
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25297)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 8)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                        be:DMrun()
                    -- With two or more players the reward is the same and only player 1 gets it; the message speaks
                    -- of the team leader.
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
                -- This group gets the Bone Blade, row 128.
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
                -- This group gets the Dbl Rapier, row 153.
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
                -- This group gets the Grand Blade, row 228.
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
                -- This group gets the Beam Magnum, row 203.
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
                -- This group gets the Mighty Talon, row 178.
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
            -- The folder is full: no reward. The quest flags cleared above go on again, so that the quest stays open.
            elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
                be:FLGset(409, 1)
                be:FLGset(381, 1)
                be:FLGset(389, 1)
                -- What g_IFLG13 stands for is not known. Flag 420 is another progress mark of the quest;
                -- n_digilfm_08.lua, the talk of Digi-Elf 8, asks for it and also sets it.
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
    -- Hard. Flag 596 would mean that the reward was already given, but nothing here sets it; the check of the form
    -- below prevents a second one.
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
            -- The quest counts as done on hard, also without the treasure.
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
            -- Most experience with form 0 or 2: the reward is form 13, MetalGarurumon.
            if local_0 == 0 or local_0 == 2 then
                -- He already has this form: no reward, and the Digi-Elf is disappointed as if the treasure were
                -- missing.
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
            -- Most experience with form 1 or 3: the reward is form 9, Alphamon.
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
    -- Very hard. Flag 597 is the same mark as 596 on hard and is not set here either.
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
            -- The quest counts as done on very hard, also without the treasure.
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
            -- Form 14, Gallantmon CM, is the reward for everybody here. Whoever has it already gets nothing.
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
