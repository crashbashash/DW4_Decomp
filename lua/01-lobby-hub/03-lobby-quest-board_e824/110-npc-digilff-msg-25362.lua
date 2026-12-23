-- sin_digi.lua
-- Lets the Digi-Lab's attendant (n_digilff, copy 1) give the talking player a new digivolution, a different one for
-- each of the four playable Digimon, with a message about it. If the player already has it, the scene runs
-- bML01004.lua instead, which asks whether to open the Digi-Lab. Which script calls it, and when, is not known.

-- Closes a window. Arguments: window kind (talk or mess), the person's model, her name (only compared with 'demo'),
-- her copy number, and a mode. Why funcCloseMessage is not used is not known.
local local_0 = function(arg_0, infoName, arg_2, ramNo, arg_4)
    if g_talk == "talk" then
        -- Mode 'noturn': the talk goes on in another window, so the person is not set back to standing and nobody may
        -- move yet.
        if infoName and arg_4 ~= "noturn" then
            be:DMsetSD("MODELCTRL", "i_bgclear", 0, "SQ_ERAS", 10)
        end
        be:DMsetSD("MODELCTRL", "i_" .. g_talk .. "wn", 0, "SQ_CLOSEL")
        be:DMsetSD("MODELCTRL", infoName .. "ic", 0, "SQ_CLOSEL")
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT03/font00/CLR")
    else
        be:DMsetSD("MODELCTRL", "i_" .. g_talk .. "wn", 0, "SQ_CLOSE")
    end
    -- With 'demo' or 'noturn' it only waits until the window is gone. Otherwise the players' displays come back and
    -- players and enemies may act again.
    if infoName == "demo" or arg_2 == "demo" or ramNo == "demo" or arg_4 == "demo" or arg_4 == "noturn" then
        be:DMchkSD("MODELCTRL", "i_" .. arg_0 .. "wn", 0, "ISRUN", "!=0")
    else
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMchkSD("MODELCTRL", "i_" .. arg_0 .. "wn", 0, "ISRUN", "!=0")
        be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
        be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
    end
    if infoName and arg_4 ~= "noturn" then
        -- The person stands again: the copy named in the call, or else the one noted in g_npcRamNo.
        if ramNo then
            be:DMsetSD("MODELCTRL", infoName, ramNo, "SQ_WAIT")
        else
            be:DMsetSD("MODELCTRL", infoName, g_npcRamNo, "SQ_WAIT")
        end
    end
end
-- The first three are the attendant's words, the next four name the digivolution received: Agumon, Veemon, Guilmon,
-- Dorumon.
mswk25362 = "TALKFONT02/font00/I<576>"
mswk25363 = "TALKFONT02/font00/I<577>"
mswk25364 = "TALKFONT02/font00/I<578>"
mswk25365 = "TALKFONT01/font00/I<579>"
mswk25366 = "TALKFONT01/font00/I<580>"
mswk25367 = "TALKFONT01/font00/I<581>"
mswk25368 = "TALKFONT01/font00/I<582>"
-- This text and the next are not used in this file; what they say is not known.
mswk25369 = "TALKFONT02/font00/I<182>"
mswk25370 = "TALKFONT02/font00/I<186>"
-- Players and enemies stand still and the players' displays are hidden for the talk.
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
-- g_messPlayerNo is the player who is talking. Agumon gets form 3, Dorumon.
if be:SYSgetPlayerName(g_messPlayerNo) == "p_agumon" then
    if be:SYSisGetShinkaDigimon(g_messPlayerNo, 3) == 0 then
        -- The form is given at once, before the talk about it is shown.
        be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 3)
        funcOneMessage(mswk25362)
        funcOneMessage(mswk25363)
        -- Her window closes, a message without a speaker names the new digivolution, then she speaks once more.
        local_0("talk", "n_digilff", "デジルフ", 1, "noturn")
        funcOpenMessage("mess")
        funcOneMessage(mswk25368)
        local_0("mess", "n_digilff", "デジルフ", 1, "noturn")
        funcOpenMessage("talk", "n_digilff", "デジルフ", 1)
        funcOneMessage(mswk25364)
        local_0("talk", "n_digilff", "デジルフ", 1)
        -- Shows the players' displays again, which the closing function has already done just before.
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    -- He already has the form: only the question whether to open the Digi-Lab follows.
    elseif be:SYSisGetShinkaDigimon(g_messPlayerNo, 3) == 1 then
        be:DMsetLua("bML01004.lua")
        be:DMrun()
    end
-- The same for Veemon, who gets form 2, Guilmon.
elseif be:SYSgetPlayerName(g_messPlayerNo) == "p_vmon" then
    if be:SYSisGetShinkaDigimon(g_messPlayerNo, 2) == 0 then
        be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 2)
        funcOneMessage(mswk25362)
        funcOneMessage(mswk25363)
        local_0("talk", "n_digilff", "デジルフ", 1, "noturn")
        funcOpenMessage("mess")
        funcOneMessage(mswk25367)
        local_0("mess", "n_digilff", "デジルフ", 1, "noturn")
        funcOpenMessage("talk", "n_digilff", "デジルフ", 1)
        funcOneMessage(mswk25364)
        local_0("talk", "n_digilff", "デジルフ", 1)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSisGetShinkaDigimon(g_messPlayerNo, 2) == 1 then
        be:DMsetLua("bML01004.lua")
        be:DMrun()
    end
-- The same for Guilmon (p_girumon), who gets form 0, Agumon.
elseif be:SYSgetPlayerName(g_messPlayerNo) == "p_girumon" then
    if be:SYSisGetShinkaDigimon(g_messPlayerNo, 0) == 0 then
        be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 0)
        funcOneMessage(mswk25362)
        funcOneMessage(mswk25363)
        local_0("talk", "n_digilff", "デジルフ", 1, "noturn")
        funcOpenMessage("mess")
        funcOneMessage(mswk25365)
        local_0("mess", "n_digilff", "デジルフ", 1, "noturn")
        funcOpenMessage("talk", "n_digilff", "デジルフ", 1)
        funcOneMessage(mswk25364)
        local_0("talk", "n_digilff", "デジルフ", 1)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSisGetShinkaDigimon(g_messPlayerNo, 0) == 1 then
        be:DMsetLua("bML01004.lua")
        be:DMrun()
    end
-- The same for Dorumon, who gets form 1, Veemon.
elseif be:SYSgetPlayerName(g_messPlayerNo) == "p_dorumon" then
    if be:SYSisGetShinkaDigimon(g_messPlayerNo, 1) == 0 then
        be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 1)
        funcOneMessage(mswk25362)
        funcOneMessage(mswk25363)
        local_0("talk", "n_digilff", "デジルフ", 1, "noturn")
        funcOpenMessage("mess")
        funcOneMessage(mswk25366)
        local_0("mess", "n_digilff", "デジルフ", 1, "noturn")
        funcOpenMessage("talk", "n_digilff", "デジルフ", 1)
        funcOneMessage(mswk25364)
        local_0("talk", "n_digilff", "デジルフ", 1)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSisGetShinkaDigimon(g_messPlayerNo, 1) == 1 then
        be:DMsetLua("bML01004.lua")
        be:DMrun()
    end
-- Any other Digimon, such as a digivolved form, gets nothing new and goes straight to the Digi-Lab question.
else
    be:DMsetLua("bML01004.lua")
    be:DMrun()
end
