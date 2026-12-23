-- n_digilff_00.lua
-- Talk with the Bank Keeper (n_digilff, copy 0), who stores items and money. She greets the player, at more length
-- the first time, and bML01005.lua then asks whether to open the bank. After the opening lessons the bank is closed
-- while flag 572 is on, which the quest Trader Hall sets and clears.

-- Flag 1: the lessons at the beginning of the story. The bank is always open then.
if be:FLGisOn(1) == 1 then
    -- Flag 30: she has introduced the bank once; for the rest of the lessons her greeting is short. After the lessons
    -- this flag is not asked.
    if be:FLGisOn(30) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10738 = "TALKFONT02/font00/I<177>"
        funcOneMessage(mswk10738)
        mswk10739 = "TALKFONT02/font00/I<178>"
        funcOneMessage(mswk10739)
        -- Offers two answers: open the bank, or end the talk.
        be:DMsetLua("bML01005.lua")
        be:DMrun()
        be:FLGset(30, 1)
    elseif be:FLGisOn(30) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10740 = "TALKFONT02/font00/I<179>"
        funcOneMessage(mswk10740)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
    else
        -- The developers' warning that the talk has a gap; it shows nothing and cannot be reached.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(1) == 0 then
    -- g_lFLG06: she has given the long greeting during this visit. Unlike flag 30 it is forgotten when the stage is
    -- left.
    if be:FLGisOn(572) == 0 and g_lFLG06 ~= 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10741 = "TALKFONT02/font00/I<177>"
        funcOneMessage(mswk10741)
        mswk10742 = "TALKFONT02/font00/I<178>"
        funcOneMessage(mswk10742)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
        g_lFLG06 = 1
    elseif be:FLGisOn(572) == 0 and g_lFLG06 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10743 = "TALKFONT02/font00/I<179>"
        funcOneMessage(mswk10743)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
    -- Flag 572 (progress of the quest Trader Hall) is on: she says the bank is out of order, and no choice follows.
    elseif be:FLGisOn(572) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10744 = "TALKFONT02/font00/I<180>"
        funcOneMessage(mswk10744)
        mswk10745 = "TALKFONT02/font00/I<181>"
        funcOneMessage(mswk10745)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
