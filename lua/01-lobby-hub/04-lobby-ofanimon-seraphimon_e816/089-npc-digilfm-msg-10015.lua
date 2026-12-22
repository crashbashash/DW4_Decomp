if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "レベル＆ＨＰ＆ＭＰスタッフ")
        mswk10015 = "TALKFONT02/font00/I<406>"
        funcOneMessage(mswk10015)
        be:DMsetLua("bML02030.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
