if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "ステータス・スタッフ")
        mswk10050 = "TALKFONT02/font00/I<402>"
        funcOneMessage(mswk10050)
        be:DMsetLua("bML02092.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
