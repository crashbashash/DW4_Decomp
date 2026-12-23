-- boot.lua
-- Runs first in the stage and lists the files to load: the joined players' m_ models and weapons (every one when
-- nobody has joined), then the language and light packs. Also defines PintmessOpen, with which the matf scripts show
-- a floor point's name to each player who steps on it. Four of the seven file helpers are never called here.

-- Players' p_ models, or for three or four players the simpler q_ ones (fewer points, one picture). Never called
-- here: this stage loads the m_ models further down. How m_ differs is not known.
local setFileNames = function()
    if be:SYSisJoinPlayer(0) == 1 then
        local local_0
        local count = 0
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                count = count + 1
            end
        end
        if count <= 2 then
            for playerIndex = 0, 3 do
                if be:SYSisJoinPlayer(playerIndex) == 1 then
                    be:CFLsetName("_common/" .. be:SYSgetPlayerName(playerIndex) .. ".igb")
                end
            end
        else
            for playerIndex = 0, 3 do
                if be:SYSisJoinPlayer(playerIndex) == 1 then
                    local playerName = be:SYSgetPlayerName(playerIndex)
                    local local_6 = gsub(playerName, "p_", "q_")
                    be:CFLsetName("_common/" .. local_6 .. ".igb")
                end
            end
        end
    -- Nobody has joined: load the models of all 16 forms.
    else
        be:CFLsetName("_common/p_agumon.igb")
        be:CFLsetName("_common/p_alpha.igb")
        be:CFLsetName("_common/p_angelr.igb")
        be:CFLsetName("_common/p_beelzeb.igb")
        be:CFLsetName("_common/p_dorumon.igb")
        be:CFLsetName("_common/p_dukecrim.igb")
        be:CFLsetName("_common/p_girumon.igb")
        be:CFLsetName("_common/p_hekabut.igb")
        be:CFLsetName("_common/p_impdrafm.igb")
        be:CFLsetName("_common/p_vmon.igb")
        be:CFLsetName("_common/p_wargrey.igb")
        be:CFLsetName("_common/p_weregaru.igb")
        be:CFLsetName("_common/p_impdrapm.igb")
        be:CFLsetName("_common/p_susanoo.igb")
        be:CFLsetName("_common/p_metalgaru.igb")
        be:CFLsetName("_common/p_bwargrey.igb")
    end
end
-- Weapon models: those in the three weapon places of each joined player, or all of them when nobody has joined.
local setFileNames2 = function()
    if be:SYSisJoinPlayer(0) == 1 then
        local local_0
        local local_1
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                for slot = 0, 2 do
                    local weaponName = be:SYSgetWeaponName(playerIndex, slot)
                    if weaponName then
                        be:CFLsetName("_common/" .. weaponName .. ".igb")
                    end
                end
            end
        end
    else
        be:CFLsetName("_common/w_arm01.igb")
        be:CFLsetName("_common/w_arm02.igb")
        be:CFLsetName("_common/w_arm03.igb")
        be:CFLsetName("_common/w_arm04.igb")
        be:CFLsetName("_common/w_arm05.igb")
        be:CFLsetName("_common/w_arm06.igb")
        be:CFLsetName("_common/w_arm07.igb")
        be:CFLsetName("_common/w_axe01.igb")
        be:CFLsetName("_common/w_axe02.igb")
        be:CFLsetName("_common/w_axe03.igb")
        be:CFLsetName("_common/w_axe04.igb")
        be:CFLsetName("_common/w_axe05.igb")
        be:CFLsetName("_common/w_axe06.igb")
        be:CFLsetName("_common/w_common01.igb")
        be:CFLsetName("_common/w_common02.igb")
        be:CFLsetName("_common/w_common03.igb")
        be:CFLsetName("_common/w_common04.igb")
        be:CFLsetName("_common/w_common05.igb")
        be:CFLsetName("_common/w_common06.igb")
        be:CFLsetName("_common/w_common07.igb")
        be:CFLsetName("_common/w_cutlas01.igb")
        be:CFLsetName("_common/w_cutlas02.igb")
        be:CFLsetName("_common/w_cutlas03.igb")
        be:CFLsetName("_common/w_cutlas04.igb")
        be:CFLsetName("_common/w_cutlas05.igb")
        be:CFLsetName("_common/w_cutlas06.igb")
        be:CFLsetName("_common/w_cutlas07.igb")
        be:CFLsetName("_common/w_dagger01.igb")
        be:CFLsetName("_common/w_dagger02.igb")
        be:CFLsetName("_common/w_dagger03.igb")
        be:CFLsetName("_common/w_dagger04.igb")
        be:CFLsetName("_common/w_dagger05.igb")
        be:CFLsetName("_common/w_dagger06.igb")
        be:CFLsetName("_common/w_glave01.igb")
        be:CFLsetName("_common/w_glave02.igb")
        be:CFLsetName("_common/w_glave03.igb")
        be:CFLsetName("_common/w_glave04.igb")
        be:CFLsetName("_common/w_glave05.igb")
        be:CFLsetName("_common/w_glave06.igb")
        be:CFLsetName("_common/w_gun01.igb")
        be:CFLsetName("_common/w_gun02.igb")
        be:CFLsetName("_common/w_gun03.igb")
        be:CFLsetName("_common/w_gun04.igb")
        be:CFLsetName("_common/w_gun05.igb")
        be:CFLsetName("_common/w_gun06.igb")
        be:CFLsetName("_common/w_gun07.igb")
        be:CFLsetName("_common/w_gun08.igb")
        be:CFLsetName("_common/w_katana01.igb")
        be:CFLsetName("_common/w_katana02.igb")
        be:CFLsetName("_common/w_katana03.igb")
        be:CFLsetName("_common/w_katana04.igb")
        be:CFLsetName("_common/w_katana05.igb")
        be:CFLsetName("_common/w_katana06.igb")
        be:CFLsetName("_common/w_maul01.igb")
        be:CFLsetName("_common/w_maul02.igb")
        be:CFLsetName("_common/w_maul03.igb")
        be:CFLsetName("_common/w_maul04.igb")
        be:CFLsetName("_common/w_maul05.igb")
        be:CFLsetName("_common/w_maul06.igb")
        be:CFLsetName("_common/w_maul07.igb")
        be:CFLsetName("_common/w_saber01.igb")
        be:CFLsetName("_common/w_saber02.igb")
        be:CFLsetName("_common/w_saber03.igb")
        be:CFLsetName("_common/w_saber04.igb")
        be:CFLsetName("_common/w_saber05.igb")
        be:CFLsetName("_common/w_saber06.igb")
        be:CFLsetName("_common/w_saber07.igb")
        be:CFLsetName("_common/w_sword01.igb")
        be:CFLsetName("_common/w_sword02.igb")
        be:CFLsetName("_common/w_sword03.igb")
        be:CFLsetName("_common/w_sword04.igb")
        be:CFLsetName("_common/w_sword05.igb")
        be:CFLsetName("_common/w_sword06.igb")
        be:CFLsetName("_common/w_sp0203.igb")
    end
end
-- The enemy group file for normal, hard or very hard. Never called here.
local setFileNames3 = function()
    if be:SYSgetDifficulty() == 0 then
        be:CFLsetName(be:CFLgetFolderName() .. "/separate/generatorN.igb")
    elseif be:SYSgetDifficulty() == 1 then
        be:CFLsetName(be:CFLgetFolderName() .. "/separate/generatorH.igb")
    else
        be:CFLsetName(be:CFLgetFolderName() .. "/separate/generatorV.igb")
    end
end
-- Camera files, by the camera setting of the options. Never called here.
local setFileNames4 = function(...)
    local local_1 = be:CFLgetFolderName() .. "/separate/"
    if be:SYSgetCameraMode() == 0 then
        be:CFLsetName(local_1 .. "aaaCamera.igb")
    else
        be:CFLsetName(local_1 .. "aaaCameraL.igb")
    end
    if arg.n ~= 0 then
        be:CFLsetName(local_1 .. "ACMR_pack.igb")
        if be:SYSgetIsPackOnly() == 0 then
            local local_2
            for i = 1, arg.n do
                be:CFLsetName(local_1 .. arg[i] .. ".igb")
            end
        end
    end
end
-- Files of the version's region; in this version always AUS_. Never called here.
local setFileNames5 = function(...)
    local list = {"AJP_", "AUS_", "AEU_"}
    local local_2 = be:SYSgetArea() + 1
    local local_3 = be:CFLgetFolderName() .. "/separate/" .. list[local_2]
    be:CFLsetName(local_3 .. "pack.igb")
    if be:SYSgetIsPackOnly() == 0 then
        local local_4
        for i = 1, arg.n do
            be:CFLsetName(local_3 .. arg[i] .. ".igb")
        end
    end
end
-- Files of the version's language; in this version always USA_.
local setFileNames6 = function(...)
    local list = {"JPN_", "USA_", "ENG_", "FRA_", "ITA_", "GER_", "SPN_"}
    local local_2 = be:SYSgetCountry() + 1
    local local_3 = be:CFLgetFolderName() .. "/separate/" .. list[local_2]
    be:CFLsetName(local_3 .. "pack.igb")
    -- SYSgetIsPackOnly is always 1 in this version, so only the pack is loaded and the names passed in are not used.
    if be:SYSgetIsPackOnly() == 0 then
        local local_4
        for i = 1, arg.n do
            be:CFLsetName(local_3 .. arg[i] .. ".igb")
        end
    end
end
-- Light files, LS_ or LH_ by the light setting of the options.
local setFileNames7 = function(...)
    local local_1 = be:CFLgetFolderName() .. "/separate/"
    if be:SYSgetLightMode() == 0 then
        local_1 = local_1 .. "LS_"
    else
        local_1 = local_1 .. "LH_"
    end
    be:CFLsetName(local_1 .. "pack.igb")
    if be:SYSgetIsPackOnly() == 0 then
        local local_2
        for i = 1, arg.n do
            be:CFLsetName(local_1 .. arg[i] .. ".igb")
        end
    end
end
-- The list itself starts here: empty it, then add the m_ model of each joined player.
be:CFLclear()
if be:SYSisJoinPlayer(0) == 1 then
    local local_7
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            local playerName = be:SYSgetPlayerName(playerIndex)
            local local_12 = gsub(playerName, "p_", "m_")
            be:CFLsetName("_common/" .. local_12 .. ".igb")
        end
    end
else
    be:CFLsetName("_common/m_agumon.igb")
    be:CFLsetName("_common/m_alpha.igb")
    be:CFLsetName("_common/m_angelr.igb")
    be:CFLsetName("_common/m_beelzeb.igb")
    be:CFLsetName("_common/m_dorumon.igb")
    be:CFLsetName("_common/m_dukecrim.igb")
    be:CFLsetName("_common/m_girumon.igb")
    be:CFLsetName("_common/m_hekabut.igb")
    be:CFLsetName("_common/m_impdrafm.igb")
    be:CFLsetName("_common/m_vmon.igb")
    be:CFLsetName("_common/m_wargrey.igb")
    be:CFLsetName("_common/m_weregaru.igb")
    be:CFLsetName("_common/m_impdrapm.igb")
    be:CFLsetName("_common/m_susanoo.igb")
    be:CFLsetName("_common/m_metalgaru.igb")
    be:CFLsetName("_common/m_bwargrey.igb")
end
setFileNames2()
setFileNames6("FontTree", "DBBase", "pcnumic", "zzstchgwb", "zzstchgwn", "stpnl01", "stpnl03", "stpnl04", "healnum", "stbase")
setFileNames7("BGG00n", "BGG00s", "BGJ00n", "BGJ00s")
-- arg_0 is the place where the pointer model i_pointcur appears; then the name's text for players 1 to 4 and for
-- somebody playing alone.
PintmessOpen = function(arg_0, text, text2, text3, text4, text5)
    local local_6 = 0
    local local_7 = 0
    local local_8 = 0
    local local_9 = 0
    local local_10
    if not g_pointname then
        g_pointname = 0
    end
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            -- 2: the player has just stepped onto the point, so open pointer, panel and name.
            if be:MATgetPlayerMatStat(playerIndex) == 2 then
                -- Somebody playing alone gets number 4: the fifth text, with its own centred line, color and panel.
                if g_joincount == 1 then
                    playerIndex = 4
                end
                if be:MDLisLive("i_pointcur", playerIndex) == 0 then
                    be:sd("MODELCTRL", "i_pointcur", playerIndex, "GENERATE", arg_0 .. "/SQ_OPEN" .. playerIndex)
                elseif be:MDLisLive("i_pointcur", playerIndex) == 1 then
                    be:sd("MODELCTRL", "i_pointcur", playerIndex, "SQ_OPEN" .. playerIndex)
                end
                be:sd("MODELCTRL", "i_stpnl06", playerIndex, "SQ_OPEN")
                if playerIndex == 0 then
                    be:sd("TEXTCTL", nil, -1, "COLOR", "POINTFONT00/font00/V<0.9,0.747,0.747>")
                    be:sd("TEXTCTL", nil, -1, "TEXTSET", text)
                elseif playerIndex == 1 then
                    be:sd("TEXTCTL", nil, -1, "COLOR", "POINTFONT00/font01/V<0.747,0.747,0.9>")
                    be:sd("TEXTCTL", nil, -1, "TEXTSET", text2)
                elseif playerIndex == 2 then
                    be:sd("TEXTCTL", nil, -1, "COLOR", "POINTFONT00/font02/V<0.9,0.9,0.747>")
                    be:sd("TEXTCTL", nil, -1, "TEXTSET", text3)
                elseif playerIndex == 3 then
                    be:sd("TEXTCTL", nil, -1, "COLOR", "POINTFONT00/font03/V<0.747,0.9,0.747>")
                    be:sd("TEXTCTL", nil, -1, "TEXTSET", text4)
                elseif playerIndex == 4 then
                    be:sd("TEXTCTL", nil, -1, "ALIGN", "POINTFONT00/font04/CENTER")
                    be:sd("TEXTCTL", nil, -1, "COLOR", "POINTFONT00/font04/V<0.419,0.725,0.780>")
                    be:sd("TEXTCTL", nil, -1, "TEXTSET", text5)
                end
                be:sd("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font0" .. playerIndex .. "/SET")
            -- 1: the player is just leaving the point, so close them again.
            elseif be:MATgetPlayerMatStat(playerIndex) == 1 then
                if g_joincount == 1 then
                    playerIndex = 4
                end
                if be:MDLisLive("i_pointcur", playerIndex) == 1 then
                    be:sd("MODELCTRL", "i_pointcur", playerIndex, "SQ_CLOSE")
                elseif be:MDLisLive("i_pointcur", playerIndex) == 0 then
                    be:sd("MODELCTRL", "i_pointcur", playerIndex, "SQ_ERAS")
                end
                be:sd("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font0" .. playerIndex .. "/CLR")
                be:sd("MODELCTRL", "i_stpnl06", playerIndex, "SQ_CLOSE")
            end
        end
    end
end
