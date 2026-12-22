if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "アビリティそうびスタッフ")
        mswk10057 = "TALKFONT02/font00/I<408>"
        funcOneMessage(mswk10057)
        be:DMsetLua("bML02061.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
