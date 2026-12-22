if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "ＭＰワザ・スタッフ")
        mswk10058 = "TALKFONT02/font00/I<409>"
        funcOneMessage(mswk10058)
        be:DMsetLua("bML02081.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
