-- n_digilff_04.lua
-- Talk with the female Digi-Elf number 4, who goes on to the script bML01005 even during the lessons; flag 30 (shop
-- NPC dialogue) shortens her greeting there. After the lessons she only talks once flag 572 (quest board chain
-- progress 1) is on.
if be:FLGisOn(1) == 1 then
    if be:FLGisOn(30) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11183 = "TALKFONT02/font00/I<145>"
        funcOneMessage(mswk11183)
        mswk11184 = "TALKFONT02/font00/I<146>"
        funcOneMessage(mswk11184)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
        be:FLGset(30, 1)
    elseif be:FLGisOn(30) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11185 = "TALKFONT02/font00/I<147>"
        funcOneMessage(mswk11185)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(1) == 0 then
    if be:FLGisOn(572) == 0 and g_lFLG06 ~= 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11186 = "TALKFONT02/font00/I<145>"
        funcOneMessage(mswk11186)
        mswk11187 = "TALKFONT02/font00/I<146>"
        funcOneMessage(mswk11187)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
        g_lFLG06 = 1
    elseif be:FLGisOn(572) == 0 and g_lFLG06 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11188 = "TALKFONT02/font00/I<147>"
        funcOneMessage(mswk11188)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
    elseif be:FLGisOn(572) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11189 = "TALKFONT02/font00/I<148>"
        funcOneMessage(mswk11189)
        mswk11190 = "TALKFONT02/font00/I<149>"
        funcOneMessage(mswk11190)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
