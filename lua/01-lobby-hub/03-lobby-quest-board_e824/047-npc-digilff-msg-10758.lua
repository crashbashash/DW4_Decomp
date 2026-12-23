-- n_digilff_02.lua
-- Talk with the Card Keeper (n_digilff, copy 2), who collects trading cards and checks Booster Packs. During the
-- opening lessons (flag 1) she only talks; afterwards bML01001.lua asks whether to go to the card shop. Her words are
-- longer at the first talk in the lessons and, after them, at the first talk of each visit.

-- Flag 1: the lessons at the beginning. The card shop is not offered yet.
if be:FLGisOn(1) == 1 then
    -- Flag 29: she has introduced herself once. Only this talk asks for it, to shorten her words during the lessons.
    if be:FLGisOn(29) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10758 = "TALKFONT02/font00/I<189>"
        funcOneMessage(mswk10758)
        mswk10759 = "TALKFONT02/font00/I<190>"
        funcOneMessage(mswk10759)
        mswk10760 = "TALKFONT02/font00/I<191>"
        funcOneMessage(mswk10760)
        mswk10761 = "TALKFONT02/font00/I<192>"
        funcOneMessage(mswk10761)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        be:FLGset(29, 1)
    elseif be:FLGisOn(29) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10762 = "TALKFONT02/font00/I<193>"
        funcOneMessage(mswk10762)
        mswk10763 = "TALKFONT02/font00/I<192>"
        funcOneMessage(mswk10763)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(1) == 0 then
    -- g_lFLG05: she has given the long greeting during this visit. It is forgotten when the stage is left.
    if g_lFLG05 ~= 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10764 = "TALKFONT02/font00/I<189>"
        funcOneMessage(mswk10764)
        mswk10765 = "TALKFONT02/font00/I<190>"
        funcOneMessage(mswk10765)
        mswk10766 = "TALKFONT02/font00/I<194>"
        funcOneMessage(mswk10766)
        -- Offers two answers: go to the card shop, or end the talk.
        be:DMsetLua("bML01001.lua")
        be:DMrun()
        g_lFLG05 = 1
    elseif g_lFLG05 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10767 = "TALKFONT02/font00/I<195>"
        funcOneMessage(mswk10767)
        be:DMsetLua("bML01001.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
