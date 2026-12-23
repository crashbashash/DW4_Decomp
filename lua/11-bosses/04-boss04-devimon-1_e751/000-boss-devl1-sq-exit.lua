-- wf5_f_devl1.lua
-- Called by Devimon's sequences when he takes over an f_devl1b, the model that e_mecha4bs enemies turn into and that
-- he changes over to after a fatal hit. He reappears in its place with new HP for the difficulty, less 10% for each
-- such change so far. A third branch, 'exit', has no known caller.

-- Called from his sequence SQ_EXIT1: he leaves, and the scene waits until his model is gone.
if be:MDLisCallName("entr") == 1 then
    be:DMsetSD("MODELCTRL", "f_devl1", 0, "SQ_EXIT")
    be:DMchkSD("MODELCTRL", "f_devl1", 0, "ISRUN", "==1")
    -- Counts the changes, 9 at most, so that he always keeps at least a tenth of his HP.
    if g_devl1chgCount < 9 then
        g_devl1chgCount = g_devl1chgCount + 1
    end
    -- Normal, hard, very hard. The second number is his HP; g_devl1b is the stored place of the f_devl1b model.
    if be:SYSgetDifficulty() == 0 then
        be:DMsetSD("MODELCTRL", "f_devl1", 0, "GENERATE", "I<360>/I<2620>/" .. g_devl1b .. "/V<0.0,0.0,0.0>/SQ_NENTR")
    elseif be:SYSgetDifficulty() == 1 then
        be:DMsetSD("MODELCTRL", "f_devl1", 0, "GENERATE", "I<361>/I<14520>/" .. g_devl1b .. "/V<0.0,0.0,0.0>/SQ_NENTR")
    elseif be:SYSgetDifficulty() == 2 then
        be:DMsetSD("MODELCTRL", "f_devl1", 0, "GENERATE", "I<362>/I<26620>/" .. g_devl1b .. "/V<0.0,0.0,0.0>/SQ_NENTR")
    end
    -- The f_devl1b whose place he takes vanishes; g_Ramno is its copy number, stored by wf2_f_devl1b.lua.
    be:DMsetSD("MODELCTRL", "f_devl1b", g_Ramno, "SQ_ERAS")
    g_devl1blive = g_devl1blive + -1
    be:DMrun()
-- Called from SQ_NENTR, the sequence he reappears with: each change so far costs him 10% of his HP.
elseif be:MDLisCallName("bexit") == 1 then
    be:MDLaddHp(-(be:MDLgetHp() * 0.1 * g_devl1chgCount))
    -- If his HP bar is on the screen, it is set to the new HP.
    if be:MDLisLive("i_bosshp04", 0) == 1 then
        be:sd("METERCTRL", "bshp04", 0, "SETMODELHP", "f_devl1/I<0>", 1)
    end
-- If any of the three e_mecha4bs is there, SQ_EXIT is sent to number -2, a copy not in use, so not to the living
-- ones. No sequence is known to call with this word.
elseif be:MDLisCallName("exit") == 1 then
    local local_0
    local local_1 = 0
    for ramNo = 0, 2 do
        if be:MDLisLive("e_mecha4bs", ramNo) == 1 then
            local_1 = 1
        end
    end
    if local_1 == 1 then
        be:sd("MODELCTRL", "e_mecha4bs", -2, "SQ_EXIT")
    end
end
