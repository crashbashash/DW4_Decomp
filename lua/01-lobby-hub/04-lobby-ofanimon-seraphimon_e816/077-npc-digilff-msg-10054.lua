if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "きほんパラメータ・スタッフ")
        mswk10054 = "TALKFONT02/font00/I<406>"
        funcOneMessage(mswk10054)
        be:DMsetLua("bML02037.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
