if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "ウェポン・ユニット・スタッフ")
        mswk10013 = "TALKFONT02/font00/I<424>"
        funcOneMessage(mswk10013)
        be:DMsetLua("bML02095.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
