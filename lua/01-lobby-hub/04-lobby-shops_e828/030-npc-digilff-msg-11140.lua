-- n_digilff_01.lua
-- Talk with the Digi-Elf of the armor shop. During flag 1 (chapter: the lessons at the beginning) she only talks and
-- sets flag 32 (shop NPC dialogue); later she offers the shop, but only talks once flag 574 (quest board chain
-- progress 3) is on.
if be:FLGisOn(1) == 1 then
    if be:FLGisOn(32) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11140 = "TALKFONT02/font00/I<103>"
        funcOneMessage(mswk11140)
        mswk11141 = "TALKFONT02/font00/I<104>"
        funcOneMessage(mswk11141)
        mswk11142 = "TALKFONT02/font00/I<105>"
        funcOneMessage(mswk11142)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        be:FLGset(32, 1)
    elseif be:FLGisOn(32) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11143 = "TALKFONT02/font00/I<106>"
        funcOneMessage(mswk11143)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(1) == 0 then
    if be:FLGisOn(574) == 0 and g_lFLG07 ~= 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11144 = "TALKFONT02/font00/I<107>"
        funcOneMessage(mswk11144)
        mswk11145 = "TALKFONT02/font00/I<104>"
        funcOneMessage(mswk11145)
        mswk11146 = "TALKFONT02/font00/I<108>"
        funcOneMessage(mswk11146)
        be:DMsetLua("bML01010.lua")
        be:DMrun()
        g_lFLG07 = 1
    elseif be:FLGisOn(574) == 0 and g_lFLG07 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11147 = "TALKFONT02/font00/I<109>"
        funcOneMessage(mswk11147)
        be:DMsetLua("bML01010.lua")
        be:DMrun()
    elseif be:FLGisOn(574) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11148 = "TALKFONT02/font00/I<110>"
        funcOneMessage(mswk11148)
        mswk11149 = "TALKFONT02/font00/I<111>"
        funcOneMessage(mswk11149)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
