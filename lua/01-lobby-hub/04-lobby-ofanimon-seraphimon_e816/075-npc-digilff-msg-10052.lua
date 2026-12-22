if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "アーマ・ボード・スタッフ")
        mswk10052 = "TALKFONT02/font00/I<404>"
        funcOneMessage(mswk10052)
        be:DMsetLua("bML02098.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
