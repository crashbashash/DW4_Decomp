if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11425 = "TALKFONT01/font00/I<14>"
        funcOneMessage(mswk11425)
        mswk11426 = "TALKFONT01/font00/I<15>"
        funcOneMessage(mswk11426)
        mswk11427 = "TALKFONT01/font00/I<16>"
        funcOneMessage(mswk11427)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
