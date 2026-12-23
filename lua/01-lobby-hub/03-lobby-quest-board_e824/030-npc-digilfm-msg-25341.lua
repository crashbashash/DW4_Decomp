-- treasure08.lua
-- Called by the talk of the Digi-Elf n_digilfm 10, who has more to say once all seven quests of the difficulty are
-- done. Player 1 gets a weapon that depends on his Digimon (normal) or a new digivolution (hard, very hard). Flag
-- 476, 478 or 480 records that the difficulty's reward was given; with a full folder or the digivolution already
-- owned there is only a talk.
mswk25341 = "TALKFONT02/font00/I<658>"
mswk25342 = "TALKFONT02/font00/I<659>"
mswk25343 = "TALKFONT02/font00/I<660>"
mswk25344 = "TALKFONT01/font00/I<661>"
mswk25345 = "TALKFONT01/font00/I<662>"
mswk25346 = "TALKFONT01/font00/I<663>"
mswk25347 = "TALKFONT01/font00/I<664>"
mswk25348 = "TALKFONT01/font00/I<665>"
mswk25349 = "TALKFONT01/font00/I<666>"
mswk25350 = "TALKFONT01/font00/I<667>"
mswk25351 = "TALKFONT01/font00/I<668>"
mswk25352 = "TALKFONT01/font00/I<669>"
mswk25353 = "TALKFONT01/font00/I<670>"
mswk25354 = "TALKFONT01/font00/I<671>"
mswk25355 = "TALKFONT01/font00/I<672>"
mswk25356 = "TALKFONT01/font00/I<673>"
mswk25357 = "TALKFONT01/font00/I<674>"
mswk25358 = "TALKFONT01/font00/I<675>"
mswk25359 = "TALKFONT01/font00/I<676>"
mswk25360 = "TALKFONT02/font00/I<677>"
mswk25361 = "TALKFONT02/font00/I<678>"
-- Ends the talk that led here; the reward is then shown in a message window without a speaker.
funcCloseMessage("talk", "n_digilfm", "デジルフ", 10, "noturn")
-- Normal: a weapon. Player 1 is the team leader; only his device folder and his Digimon count.
if be:SYSgetDifficulty() == 0 then
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        -- Flag 476: reward on normal given. While it is off, n_digilfm_10.lua runs this file; once it is on, the talk
        -- just ends there.
        be:FLGset(476, 1)
        -- The Digimon are sorted into six groups, one weapon each. Why they are grouped so is not stated here.
        if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
            -- Alone or in a party the gift is the same; only the message differs, naming the team leader in a party.
            if be:SYSgetPlayerNinzu() == 1 then
                -- Row 0 of the weapon table is Battle Hawk alpha. 666 stands in the place of the revision, the same
                -- for all six weapons; why 666 is not known.
                be:SYSctlDeviceFolder("SET", 0, "weapon", 0, 666, 0)
                -- A jingle for the reward; the lobby's own sounds are started again at the end of the scene.
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25344)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 10)
                -- Shows the players' displays again, which were hidden for the talk.
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlDeviceFolder("SET", 0, "weapon", 0, 666, 0)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25350)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_impdrapm" then
            if be:SYSgetPlayerNinzu() == 1 then
                -- Weapon row 25: Long Sword alpha.
                be:SYSctlDeviceFolder("SET", 0, "weapon", 25, 666, 0)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25345)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlDeviceFolder("SET", 0, "weapon", 25, 666, 0)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25351)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
            if be:SYSgetPlayerNinzu() == 1 then
                -- Weapon row 50: Dyno Tooth alpha.
                be:SYSctlDeviceFolder("SET", 0, "weapon", 50, 666, 0)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25346)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlDeviceFolder("SET", 0, "weapon", 50, 666, 0)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25352)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" then
            if be:SYSgetPlayerNinzu() == 1 then
                -- Weapon row 75: Kamikiri Maru alpha.
                be:SYSctlDeviceFolder("SET", 0, "weapon", 75, 666, 0)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25347)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlDeviceFolder("SET", 0, "weapon", 75, 666, 0)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25353)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
            if be:SYSgetPlayerNinzu() == 1 then
                -- Weapon row 200: Beam Magnum alpha.
                be:SYSctlDeviceFolder("SET", 0, "weapon", 200, 666, 0)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25348)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlDeviceFolder("SET", 0, "weapon", 200, 666, 0)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25354)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
            if be:SYSgetPlayerNinzu() == 1 then
                -- Weapon row 175: Mighty Talon alpha.
                be:SYSctlDeviceFolder("SET", 0, "weapon", 175, 666, 0)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25349)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            elseif be:SYSgetPlayerNinzu() >= 2 then
                be:SYSctlDeviceFolder("SET", 0, "weapon", 175, 666, 0)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                funcOpenMessage("mess")
                funcOneMessage(mswk25355)
                funcCloseMessage("mess", "n_digilfm", "デジルフ", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                be:DMrun()
            end
        end
    -- Folder full: he asks for free space. Flag 476 stays off, so the reward can still be fetched later.
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        if be:SYSgetPlayerNinzu() == 1 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 10)
            funcOneMessage(mswk25341)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        elseif be:SYSgetPlayerNinzu() >= 2 then
            funcOpenMessage("talk", "n_digilfm", "デジルフ", 10)
            funcOneMessage(mswk25342)
            funcOneMessage(mswk25343)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMrun()
        end
    end
-- Hard: digivolution 10, BK WarGreymon, if player 1 does not have it yet.
elseif be:SYSgetDifficulty() == 1 then
    if be:SYSisGetShinkaDigimon(0, 10) == 0 then
        -- Flag 478: reward on hard given. The Digi-Elf's talk, n_digilfm_10.lua, asks for it.
        be:FLGset(478, 1)
        if be:SYSgetPlayerNinzu() == 1 then
            be:SYSctlShinka("SETSHINKA", 0, 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25356)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            be:DMrun()
        elseif be:SYSgetPlayerNinzu() >= 2 then
            be:SYSctlShinka("SETSHINKA", 0, 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25357)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            be:DMrun()
        end
    -- Already owned: he only says that he has nothing fitting to give. Flag 478 stays off.
    elseif be:SYSisGetShinkaDigimon(0, 10) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ", 10)
        funcOneMessage(mswk25360)
        funcOneMessage(mswk25361)
        funcCloseMessage("talk", "n_digilfm", "デジルフ", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
-- Very hard: digivolution 12, IPDramonPM, if player 1 does not have it yet.
elseif be:SYSgetDifficulty() == 2 then
    if be:SYSisGetShinkaDigimon(0, 12) == 0 then
        -- Flag 480: reward on very hard given. The Digi-Elf's talk, n_digilfm_10.lua, asks for it.
        be:FLGset(480, 1)
        if be:SYSgetPlayerNinzu() == 1 then
            be:SYSctlShinka("SETSHINKA", 0, 12)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25358)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            be:DMrun()
        elseif be:SYSgetPlayerNinzu() >= 2 then
            be:SYSctlShinka("SETSHINKA", 0, 12)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25359)
            funcCloseMessage("talk", "n_digilfm", "デジルフ", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
            be:DMrun()
        end
    elseif be:SYSisGetShinkaDigimon(0, 12) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ", 10)
        funcOneMessage(mswk25360)
        funcOneMessage(mswk25361)
        funcCloseMessage("talk", "n_digilfm", "デジルフ", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
end
