if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "ＭＰワザ＆パラメータ・スタッフ")
        mswk10059 = "TALKFONT02/font00/I<410>"
        funcOneMessage(mswk10059)
        mswk10060 = "TALKFONT02/font00/I<411>"
        funcOneMessage(mswk10060)
        be:DMsetLua("bML02086.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
