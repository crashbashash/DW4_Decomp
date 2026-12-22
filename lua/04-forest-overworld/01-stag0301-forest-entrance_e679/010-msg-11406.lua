if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11406 = "TALKFONT01/font00/I<19>"
        funcOneMessage(mswk11406)
        mswk11407 = "TALKFONT01/font00/I<20>"
        funcOneMessage(mswk11407)
        mswk11408 = "TALKFONT01/font00/I<21>"
        funcOneMessage(mswk11408)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
