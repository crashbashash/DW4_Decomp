if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "セーブ＆ロード・スタッフ")
        mswk10010 = "TALKFONT02/font00/I<421>"
        funcOneMessage(mswk10010)
        be:DMsetLua("bML02001.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
