if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "Ｘデータ＆テイコウちスタッフ")
        mswk10055 = "TALKFONT02/font00/I<406>"
        funcOneMessage(mswk10055)
        be:DMsetLua("bML02044.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
