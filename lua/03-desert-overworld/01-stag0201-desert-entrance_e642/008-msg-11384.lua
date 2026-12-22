if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11384 = "TALKFONT01/font00/I<21>"
        funcOneMessage(mswk11384)
        mswk11385 = "TALKFONT01/font00/I<22>"
        funcOneMessage(mswk11385)
        mswk11386 = "TALKFONT01/font00/I<23>"
        funcOneMessage(mswk11386)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
