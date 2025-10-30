object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'Form1'
  ClientHeight = 673
  ClientWidth = 1073
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  TextHeight = 13
  object Slika: TImage
    Left = 32
    Top = 40
    Width = 1009
    Height = 505
    OnMouseDown = SlikaMouseDown
    OnMouseMove = SlikaMouseMove
  end
  object ButtonOcisti: TButton
    Left = 904
    Top = 575
    Width = 105
    Height = 33
    Caption = 'O'#269'isti'
    TabOrder = 0
    OnClick = ButtonOcistiClick
  end
  object TextKoordinate: TEdit
    Left = 752
    Top = 581
    Width = 113
    Height = 21
    Enabled = False
    TabOrder = 1
    Text = 'TextKoordinate'
  end
end
