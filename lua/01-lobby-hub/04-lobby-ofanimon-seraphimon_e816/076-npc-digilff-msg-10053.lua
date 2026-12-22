if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "アビリティ・チップ・スタッフ")
        mswk10053 = "TALKFONT02/font00/I<405>"
        funcOneMessage(mswk10053)
        be:DMsetLua("bML02101.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
