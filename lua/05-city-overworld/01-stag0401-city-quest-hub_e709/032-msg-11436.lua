if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11436 = "TALKFONT01/font00/I<35>"
        funcOneMessage(mswk11436)
        mswk11437 = "TALKFONT01/font00/I<36>"
        funcOneMessage(mswk11437)
        mswk11438 = "TALKFONT01/font00/I<37>"
        funcOneMessage(mswk11438)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
