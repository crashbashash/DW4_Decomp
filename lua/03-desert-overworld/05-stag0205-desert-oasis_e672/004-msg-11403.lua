if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11403 = "TALKFONT01/font00/I<11>"
        funcOneMessage(mswk11403)
        mswk11404 = "TALKFONT01/font00/I<12>"
        funcOneMessage(mswk11404)
        mswk11405 = "TALKFONT01/font00/I<13>"
        funcOneMessage(mswk11405)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
