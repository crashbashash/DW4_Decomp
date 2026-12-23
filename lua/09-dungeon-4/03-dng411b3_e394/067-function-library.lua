-- func.lua
-- Library of helper functions for the stage's other scripts, loaded first in the stage. It holds the players' status
-- panels, placing players, entering and leaving a stage, talk and message windows, the Digimon info window, the Gate
-- Disk pad, healing places, and checks for the kind of a hit. Nothing happens until another script calls one of them.
_ERRORMESSAGE = function(text)
    be:MsgBox(text, 0)
end
-- Creates the status display: i_stpnl00 once for all, and i_stpnl01 to i_stpnl05 as one set of five panel parts for
-- each player, side by side.
funcPlayerStatusGenerate = function()
    be:sd("MODELCTRL", "i_stpnl00", 0, "GENERATE")
    local local_0
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            if playerIndex == 0 then
                be:sd("MODELCTRL", "i_stpnl01", 0, "GENERATE", "V<-260,-160,0>")
                be:sd("MODELCTRL", "i_stpnl02", 0, "GENERATE", "V<-260,-160,0>")
                be:sd("MODELCTRL", "i_stpnl03", 0, "GENERATE", "V<-260,-160,0>")
                be:sd("MODELCTRL", "i_stpnl04", 0, "GENERATE", "V<-260,-160,0>")
                be:sd("MODELCTRL", "i_stpnl05", 0, "GENERATE", "V<-260,-160,0>")
            elseif playerIndex == 1 then
                be:sd("MODELCTRL", "i_stpnl01", 1, "GENERATE", "V<-110,-160,0>")
                be:sd("MODELCTRL", "i_stpnl02", 1, "GENERATE", "V<-110,-160,0>")
                be:sd("MODELCTRL", "i_stpnl03", 1, "GENERATE", "V<-110,-160,0>")
                be:sd("MODELCTRL", "i_stpnl04", 1, "GENERATE", "V<-110,-160,0>")
                be:sd("MODELCTRL", "i_stpnl05", 1, "GENERATE", "V<-110,-160,0>")
            elseif playerIndex == 2 then
                be:sd("MODELCTRL", "i_stpnl01", 2, "GENERATE", "V<40,-160,0>")
                be:sd("MODELCTRL", "i_stpnl02", 2, "GENERATE", "V<40,-160,0>")
                be:sd("MODELCTRL", "i_stpnl03", 2, "GENERATE", "V<40,-160,0>")
                be:sd("MODELCTRL", "i_stpnl04", 2, "GENERATE", "V<40,-160,0>")
                be:sd("MODELCTRL", "i_stpnl05", 2, "GENERATE", "V<40,-160,0>")
            elseif playerIndex == 3 then
                be:sd("MODELCTRL", "i_stpnl01", 3, "GENERATE", "V<190,-160,0>")
                be:sd("MODELCTRL", "i_stpnl02", 3, "GENERATE", "V<190,-160,0>")
                be:sd("MODELCTRL", "i_stpnl03", 3, "GENERATE", "V<190,-160,0>")
                be:sd("MODELCTRL", "i_stpnl04", 3, "GENERATE", "V<190,-160,0>")
                be:sd("MODELCTRL", "i_stpnl05", 3, "GENERATE", "V<190,-160,0>")
            end
        end
    end
end
-- Opens the status display as a scene, then switches the pads on. g_delayTime comes from funcStageIn, so the panels
-- open when the entrance is nearly over.
funcPlayerStatusSet = function()
    if not g_delayTime then
        g_delayTime = 60
    end
    local local_0
    be:DMsetSD("MODELCTRL", "i_stpnl00", 0, "SQ_OPEN", g_delayTime + -41)
    be:DMchkSD("MODELCTRL", "i_stpnl00", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_stpnl00", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            be:DMsetSD("MODELCTRL", "i_stpnl01", playerIndex, "SQ_OPEN")
            -- This part is given the name of the player's model as its sequence, so it differs for each Digimon.
            be:DMsetSD("MODELCTRL", "i_stpnl02", playerIndex, be:SYSgetPlayerName(playerIndex))
            be:DMsetSD("MODELCTRL", "i_stpnl03", playerIndex, "SQ_OPENWN")
            be:DMsetSD("MODELCTRL", "i_stpnl04", playerIndex, "SQ_OPENWN")
            be:DMsetSD("MODELCTRL", "i_stpnl05", playerIndex, "SQ_WAIT")
        end
    end
    be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
    be:DMrun()
end
funcPlayerSet = function()
    -- With nobody registered as playing, an Agumon is put in as player 1.
    if be:SYSgetPlayerNinzu() == 0 then
        be:sd("PLAYER", "p_agumon", 0, "GENERATE")
    else
        local local_0
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "GENERATE")
                be:sd("PLAYER2", NULL, playerIndex, "GENESTAGE")
            end
        end
    end
end
-- Asks whether to leave, and goes. arg_0: stage to go to; arg_1: number of the entrance there; text: the question,
-- may be left out; arg_3 is never used.
funcStageChange = function(arg_0, arg_1, text, arg_3)
    local playerNo = be:MATgetPlayerNo()
    local hp = be:SYSctlPlayer("HP", "GETHP", playerNo, 0)
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    -- Asks only if the player who triggered it still has HP; otherwise players and enemies are simply let go again.
    if hp ~= 0 then
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BHLFOUT30")
        if text then
            be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "GENERATE", "SQ_STOPEN", 10)
            be:DMsetSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GENERATE", "V<0,-16,0>/V<0,0,0>", 10)
            be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "STCHGFONT00/font00/CENTER")
            -- The question is coloured by player: red for player 1, blue for 2, yellow for 3, green for 4.
            if playerNo == 0 then
                be:DMsetSD("TEXTCTL", nil, -1, "COLOR", "STCHGFONT00/font00/V<0.9,0.47,0.47>")
            elseif playerNo == 1 then
                be:DMsetSD("TEXTCTL", nil, -1, "COLOR", "STCHGFONT00/font00/V<0.47,0.47,0.9>")
            elseif playerNo == 2 then
                be:DMsetSD("TEXTCTL", nil, -1, "COLOR", "STCHGFONT00/font00/V<0.9,0.9,0.47>")
            elseif playerNo == 3 then
                be:DMsetSD("TEXTCTL", nil, -1, "COLOR", "STCHGFONT00/font00/V<0.47,0.9,0.47>")
            end
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", text, 10)
            be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STCHGFONT00/font00/SET", 30)
        else
            be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "GENERATE", "SQ_OPEN", 10)
            be:DMsetSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GENERATE", 10)
        end
        -- Waits until the window is there and the player has made his choice.
        be:DMchkSD("MODELCTRL", "i_zzstchgwb", playerNo, "ISRUN", "==0")
        be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISEND", "!=0")
        be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISSELECTNOW", "==1")
        if text then
            be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STCHGFONT00/font00/CLR")
            be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "SQ_CLOSE")
        else
            be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "SQ_CLOSE")
        end
        be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISEND", "==0")
        be:DMswtSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GETSELECT")
        -- First line chosen: leave the stage.
        be:DMcase(0)
        be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "DISABLE")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BHLFIN30", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BHLFIN30", "!=0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
        local local_6
        local local_7
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                local hp2 = be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
                -- For each player with 0 HP, waits until his model is gone.
                if hp2 == 0 then
                    be:DMchkSD("MODELCTRL", be:SYSgetPlayerName(playerIndex), playerIndex, "ISRUN", "!=0")
                end
            end
        end
        -- Leaving by 'trans': the players vanish one after another, 20 frames apart, before the picture closes.
        if g_StChangeKind == "trans" then
            local local_8
            local offset = 0
            be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT")
            for playerIndex = 0, 3 do
                if be:SYSisJoinPlayer(playerIndex) == 1 then
                    be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
                    offset = offset + 20
                end
            end
            be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
        else
            be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01")
        end
        -- Changes the stage only when the picture is fully covered.
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<" .. arg_1 .. ">", 10)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", arg_0, 10)
        -- Second line chosen: stay. The picture gets light again and everybody may move.
        be:DMcase(1)
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 30)
        be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
        -- Cancelled: the same as staying.
        be:DMcase(-1)
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 30)
        be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
        be:DMswtEnd()
        be:DMrun()
    else
        be:sd("PLAYER", nil, -1, "ONCTRL")
        be:sd("ENEMY", nil, -1, "ONCTRL")
    end
end
-- The players' entrance. With arg_0 'trans' they appear one after another, 20 frames apart; otherwise they just stand
-- there. Then all may act and the areas work again.
funcStageIn = function(arg_0)
    g_delayTime = 0
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    if arg_0 == "trans" then
        local local_1
        local offset = 30
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_ENTR", offset)
                offset = offset + 20
            end
        end
        g_delayTime = offset + 70
    else
        g_delayTime = 70
    end
    be:DMsetSD("PLAYER", nil, -1, "ONCTRL", g_delayTime)
    be:DMsetSD("ENEMY", nil, -1, "ONCTRL", g_delayTime)
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT", g_delayTime)
    be:DMsetSD("MATCTRL", nil, -1, "RESTART", g_delayTime)
    be:DMrun()
end
-- Opens a window. arg_0: its kind, 'talk' for a person, else a plain message; arg_1: the person's model, for the
-- picture; arg_2: the speaker's name in Japanese.
funcOpenMessage = function(arg_0, arg_1, arg_2)
    g_talk = arg_0
    if arg_0 == "talk" then
        if be:MDLisLive("i_bgclear", 0) == 0 then
            be:DMsetSD("MODELCTRL", "i_bgclear", 0, "GENERATE", "SQ_OPEN")
        elseif be:MDLisLive("i_bgclear", 0) == 1 then
            be:DMsetSD("MODELCTRL", "i_bgclear", 0, "SQ_OPEN")
        end
        be:DMsetSD("MODELCTRL", "i_" .. g_talk .. "wn", 0, "GENERATE", "SQ_OPENL")
        be:DMsetSD("MODELCTRL", arg_1 .. "ic", 0, "GENERATE", "SQ_OPENL")
        be:DMsetSD("TEXTCTL", nil, -1, "COLOR", "TALKFONT03/font00/V<0.9,0.9,0.47>")
        -- The Japanese name only selects the text for the name line. The list serves the whole game: first the staff
        -- members, each named after his subject.
        if arg_2 == "デジルフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC001)
        elseif arg_2 == "ステータス・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC002)
        elseif arg_2 == "ＨＰ＆ＭＰスタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC003)
        elseif arg_2 == "アーマ・ボード・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC004)
        elseif arg_2 == "アビリティ・チップ・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC005)
        elseif arg_2 == "きほんパラメータ・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC006)
        elseif arg_2 == "Ｘデータ＆テイコウちスタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC007)
        elseif arg_2 == "そうびスタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC008)
        elseif arg_2 == "アビリティそうびスタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC009)
        elseif arg_2 == "ＭＰワザ・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC010)
        elseif arg_2 == "ＭＰワザ＆パラメータ・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC011)
        elseif arg_2 == "セーブ＆ロード・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC013)
        elseif arg_2 == "ゲート・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC014)
        elseif arg_2 == "フォルダ・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC015)
        elseif arg_2 == "ウェポン・ユニット・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC016)
        elseif arg_2 == "アイコン・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC017)
        elseif arg_2 == "レベル＆ＨＰ＆ＭＰスタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC018)
        elseif arg_2 == "デジラボ・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC019)
        elseif arg_2 == "しんかワザ・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC020)
        elseif arg_2 == "バトルシステム・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC021)
        elseif arg_2 == "スキルシステム・スタッフ" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC022)
        -- From here on Digimon: Ophanimon, Seraphimon, Leomon, MetalEtemon, PrinceMamemon, Agumon, Veemon, Guilmon,
        -- Dorumon, WereGarurumon, BlackWarGreymon, a guard Gekomon.
        elseif arg_2 == "オファニモン" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC023)
        elseif arg_2 == "セラフィモン" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC024)
        elseif arg_2 == "レオモン" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC025)
        elseif arg_2 == "メタルエテモン" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC026)
        elseif arg_2 == "プリンスマメモン" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC027)
        elseif arg_2 == "アグモン" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC028)
        elseif arg_2 == "ブイモン" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC029)
        elseif arg_2 == "ギルモン" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC030)
        elseif arg_2 == "ドルモン" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC031)
        elseif arg_2 == "ワーガルルモン" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC032)
        elseif arg_2 == "BLウォーグレイモン" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC033)
        elseif arg_2 == "ばんぺいゲコモン" then
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswkNPC034)
        end
        -- The name appears only when the window has finished opening.
        be:DMchkSD("MODELCTRL", "i_" .. g_talk .. "wn", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_" .. g_talk .. "wn", 0, "ISSEQNAME", "SQ_OPENL", "==0")
        be:DMchkSD("MODELCTRL", "i_" .. g_talk .. "wn", 0, "ISSEQNAME", "SQ_OPENL", "!=0")
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT03/font00/SET")
    else
        be:DMsetSD("MODELCTRL", "i_" .. g_talk .. "wn", 0, "GENERATE", "SQ_OPEN")
        be:DMchkSD("MODELCTRL", "i_" .. g_talk .. "wn", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_" .. g_talk .. "wn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
        be:DMchkSD("MODELCTRL", "i_" .. g_talk .. "wn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    end
end
-- Shows one page and waits until player g_messPlayerNo presses the button; the calling script sets that number.
funcOneMessage = function(text)
    local local_1 = 0
    if g_talk == "talk" then
        -- 2 selects TALKFONT02, the text of a talk with a person; 1 selects TALKFONT01, a message without one.
        local_1 = 2
    else
        local_1 = 1
    end
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", text)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT0" .. local_1 .. "/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_" .. g_talk .. "ky", g_messPlayerNo, "GENERATE")
    be:DMchkSD("SELECTCTRL", "i_" .. g_talk .. "ky", g_messPlayerNo, "ISEND", "!=0")
    be:DMchkSD("SELECTCTRL", "i_" .. g_talk .. "ky", g_messPlayerNo, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT0" .. local_1 .. "/font00/CLR")
end
-- Shows each text given as one line of choice, with a cursor that cannot be cancelled. The caller reads the chosen
-- line from i_messcr afterwards.
funcChoiceMessage = function(...)
    local local_1
    local local_2 = 0
    local local_3 = "0,0,0"
    if g_talk == "talk" then
        local_2 = 2
        local_3 = "80,-2,0"
    else
        local_2 = 1
        local_3 = "0,-2,0"
    end
    for i = 1, arg.n do
        be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", arg[i])
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT0" .. local_2 .. "/font0" .. i .. "/SET", 12)
    end
    be:DMsetSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GENERATE", "NOCANCEL/I<" .. arg.n .. ">/V<" .. local_3 .. ">", 12)
    be:DMchkSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "ISEND", "!=0")
    be:DMchkSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "ISEND", "==0")
    for i = 1, arg.n do
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT0" .. local_2 .. "/font0" .. i .. "/CLR")
    end
end
-- Closes the window. arg_0: its kind, as when opening; infoName: the person's model; ramNo: which copy of it. arg_2
-- and arg_4 only matter for the words below.
funcCloseMessage = function(arg_0, infoName, arg_2, ramNo, arg_4)
    if g_talk == "talk" then
        be:DMsetSD("MODELCTRL", "i_bgclear", 0, "SQ_ERAS", 10)
        be:DMsetSD("MODELCTRL", "i_" .. g_talk .. "wn", 0, "SQ_CLOSEL")
        be:DMsetSD("MODELCTRL", infoName .. "ic", 0, "SQ_CLOSEL")
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT03/font00/CLR")
    else
        be:DMsetSD("MODELCTRL", "i_" .. g_talk .. "wn", 0, "SQ_CLOSE")
    end
    -- 'demo' in any place, or 'noturn' as the last value: players and enemies stay halted and the displays stay
    -- hidden. Otherwise play goes on.
    if infoName == "demo" or arg_2 == "demo" or ramNo == "demo" or arg_4 == "demo" or arg_4 == "noturn" then
        be:DMchkSD("MODELCTRL", "i_" .. arg_0 .. "wn", 0, "ISRUN", "!=0")
    else
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMchkSD("MODELCTRL", "i_" .. arg_0 .. "wn", 0, "ISRUN", "!=0")
        be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
        be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
    end
    -- The person goes back to standing, unless 'noturn' was given. Without ramNo the copy in g_npcRamNo is used.
    if infoName and arg_4 ~= "noturn" then
        if ramNo then
            be:DMsetSD("MODELCTRL", infoName, ramNo, "SQ_WAIT")
        elseif g_npcRamNo then
            be:DMsetSD("MODELCTRL", infoName, g_npcRamNo, "SQ_WAIT")
        end
    end
end
-- Info window that presents a Digimon, such as the boss: four texts appear one after another and all close 210 frames
-- after the start; sendTime delays the whole.
funcOpenDigimonInfoWin = function(text, text2, text3, text4, sendTime)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 10)
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "DMINFOFONT01/font00/CENTER", 0)
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "DMINFOFONT02/font00/CENTER", 0)
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "DMINFOFONT02/font01/CENTER", 0)
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "DMINFOFONT02/font02/CENTER", 0)
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", text, 0)
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", text2, 0)
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", text3, 0)
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", text4, 0)
    be:DMsetSD("MODELCTRL", "i_dminfown", 0, "GENERATE", "SQ_OPEN", sendTime)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "DMINFOFONT01/font00/SET", sendTime + 10)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "DMINFOFONT02/font00/SET", sendTime + 20)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "DMINFOFONT02/font01/SET", sendTime + 30)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "DMINFOFONT02/font02/SET", sendTime + 40)
    be:DMsetSD("MODELCTRL", "i_dminfown", 0, "SQ_CLOSE", sendTime + 210)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "DMINFOFONT01/font00/CLR", sendTime + 210)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "DMINFOFONT02/font00/CLR", sendTime + 210)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "DMINFOFONT02/font01/CLR", sendTime + 210)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "DMINFOFONT02/font02/CLR", sendTime + 210)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", sendTime + 240)
end
-- For the Gate Disk pad: remembers where the gate belongs and switches the pad on while all players whose model is
-- there stand on it. g_GateOn says whether it is on.
funcSecurityGate = function(gateStage, gatePos, ramNo)
    -- count: just entering; count2: staying; count3: just leaving; count4: outside; count5: players whose model is
    -- there. count3 and count4 are never used.
    local count = 0
    local count2 = 0
    local count3 = 0
    local count4 = 0
    local count5 = 0
    local local_8
    g_GateStage = gateStage
    g_GatePos = gatePos
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            if be:MDLisLive(be:SYSgetPlayerName(playerIndex), playerIndex) == 1 then
                count5 = count5 + 1
            end
            if be:MATgetPlayerMatStat(playerIndex) == 0 then
                count4 = count4 + 1
            elseif be:MATgetPlayerMatStat(playerIndex) == 1 then
                count3 = count3 + 1
            elseif be:MATgetPlayerMatStat(playerIndex) == 2 then
                count = count + 1
            elseif be:MATgetPlayerMatStat(playerIndex) == 3 then
                count2 = count2 + 1
            end
        end
    end
    if count + count2 == count5 then
        be:sd("MODELCTRL", "g_security", ramNo, "SQ_SWON")
        g_GateOn = 1
    else
        be:sd("MODELCTRL", "g_security", ramNo, "SQ_SWOF")
        g_GateOn = 0
    end
end
-- Healing place. arg_0: what it fills, 'HP', 'MP' or 'ALL'; infoName is really the model of the healing effect, not a
-- person; ramNo: which copy of it.
funcHealGate = function(arg_0, infoName, ramNo)
    local count = 0
    local count2 = 0
    local count3 = 0
    local count4 = 0
    local local_7
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            if be:MATgetPlayerMatStat(playerIndex) == 0 then
                count4 = count4 + 1
            elseif be:MATgetPlayerMatStat(playerIndex) == 1 then
                count3 = count3 + 1
            elseif be:MATgetPlayerMatStat(playerIndex) == 2 then
                -- Heals only a player who is just entering and lacks something. He is halted for it, but first the
                -- scene waits until he has landed from a jump.
                count = count + 1
                local hp = be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
                local maxHp = be:SYSctlPlayer("HP", "GETMHP", playerIndex, 0)
                local mp = be:SYSctlPlayer("MP", "GETMP", playerIndex, 0)
                local maxMp = be:SYSctlPlayer("MP", "GETMMP", playerIndex, 0)
                if arg_0 == "ALL" then
                    if hp ~= maxHp and mp ~= maxMp then
                        be:sd("PLAYER", nil, playerIndex, "OFCTRL")
                        be:DMchkSD("MODELCTRL", be:SYSgetPlayerName(playerIndex), playerIndex, "ISSEQNAME", "SQ_JUMP", "==1")
                        -- The third value shows the healing effect; when HP and MP are both filled it is given for HP
                        -- only, so that it shows once.
                        be:DMsetSD("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<" .. maxHp .. ">/I<1>")
                        be:DMsetSD("GAMERAM", nil, 0, "ADDMP", "I<" .. playerIndex .. ">/I<" .. maxMp .. ">")
                        be:DMsetSD("PLAYER", nil, playerIndex, "ONCTRL", 30)
                        be:DMrun()
                    elseif hp ~= maxHp and mp == maxMp then
                        be:sd("PLAYER", nil, playerIndex, "OFCTRL")
                        be:DMchkSD("MODELCTRL", be:SYSgetPlayerName(playerIndex), playerIndex, "ISSEQNAME", "SQ_JUMP", "==1")
                        be:DMsetSD("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<" .. maxHp .. ">/I<1>")
                        be:DMsetSD("PLAYER", nil, playerIndex, "ONCTRL", 30)
                        be:DMrun()
                    elseif hp == maxHp and mp ~= maxMp then
                        be:sd("PLAYER", nil, playerIndex, "OFCTRL")
                        be:DMchkSD("MODELCTRL", be:SYSgetPlayerName(playerIndex), playerIndex, "ISSEQNAME", "SQ_JUMP", "==1")
                        be:DMsetSD("GAMERAM", nil, 0, "ADDMP", "I<" .. playerIndex .. ">/I<" .. maxMp .. ">/I<1>")
                        be:DMsetSD("PLAYER", nil, playerIndex, "ONCTRL", 30)
                        be:DMrun()
                    else
                    end
                elseif arg_0 == "HP" then
                    if hp ~= maxHp then
                        be:sd("PLAYER", nil, playerIndex, "OFCTRL")
                        be:DMchkSD("MODELCTRL", be:SYSgetPlayerName(playerIndex), playerIndex, "ISSEQNAME", "SQ_JUMP", "==1")
                        be:DMsetSD("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<" .. maxHp .. ">/I<1>")
                        be:DMsetSD("PLAYER", nil, playerIndex, "ONCTRL", 30)
                        be:DMrun()
                    else
                    end
                elseif arg_0 == "MP" and mp ~= maxMp then
                    be:sd("PLAYER", nil, playerIndex, "OFCTRL")
                    be:DMchkSD("MODELCTRL", be:SYSgetPlayerName(playerIndex), playerIndex, "ISSEQNAME", "SQ_JUMP", "==1")
                    be:DMsetSD("GAMERAM", nil, 0, "ADDMP", "I<" .. playerIndex .. ">/I<" .. maxMp .. ">/I<1>")
                    be:DMsetSD("PLAYER", nil, playerIndex, "ONCTRL", 30)
                    be:DMrun()
                else
                end
            elseif be:MATgetPlayerMatStat(playerIndex) == 3 then
                count2 = count2 + 1
            end
        end
    end
    -- The effect goes on when the first player steps in, and off when nobody is left. count3 and count4 are never
    -- used here either.
    if count >= 1 and count2 == 0 then
        be:sd("MODELCTRL", infoName, ramNo, "SQ_SWON")
    end
    if count + count2 == 0 then
        be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF")
    end
end
-- Was the hit a charged blow with the weapon? Its kind is 20000.
funcTameWazaHitCheck = function()
    if be:MDLgetBulletKind() == 20000 then
        return 1
    else
        return 0
    end
end
-- Was the hit a technique of rows 40 to 99 of the table pcTech? Freeze, Power Down, sleep and bind are among them;
-- fire, ice, thunder, dark and poison (rows 0 to 20) are not.
funcTechWazaHitCheck = function()
    local bulletKind = be:MDLgetBulletKind()
    if 40040 <= bulletKind and bulletKind <= 40099 then
        return 1
    else
        return 0
    end
end
-- For the setup of the stage: the pads stay off until funcPlayerStatusSet switches them on.
funcStartLayerSet = function()
    be:sd("STAGECTL", nil, -1, "PADINPUT", "DISABLE")
end
-- For the beginning of the stage: takes the loading picture away and shows all layers.
funcFirstLayerSet = function()
    be:sd("LAYERCTL", nil, -1, "REMOVE", "LOADING")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "ALL/DISPON")
end
