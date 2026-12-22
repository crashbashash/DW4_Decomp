if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "そうびスタッフ")
        mswk10056 = "TALKFONT02/font00/I<407>"
        funcOneMessage(mswk10056)
        be:DMsetLua("bML02054.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
