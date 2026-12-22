if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "バトルシステム・スタッフ")
        mswk10018 = "TALKFONT02/font00/I<428>"
        funcOneMessage(mswk10018)
        be:DMsetLua("bML02068.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
