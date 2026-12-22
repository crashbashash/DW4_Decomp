if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11422 = "TALKFONT01/font00/I<11>"
        funcOneMessage(mswk11422)
        mswk11423 = "TALKFONT01/font00/I<12>"
        funcOneMessage(mswk11423)
        mswk11424 = "TALKFONT01/font00/I<13>"
        funcOneMessage(mswk11424)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
