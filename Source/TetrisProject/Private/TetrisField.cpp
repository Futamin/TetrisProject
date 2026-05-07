// Fill out your copyright notice in the Description page of Project Settings.


#include "TetrisField.h"
#include "DrawDebugHelpers.h"
#include "Components/UniformGridSlot.h"
#include "Components/UniformGridPanel.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"

// Sets default values
ATetrisField::ATetrisField()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ATetrisField::BeginPlay()
{
	Super::BeginPlay();

    // データの初期化（例：すべて0で埋め、特定箇所に値をいれる）
    for (int32 y = 0; y < FieldHeight; y++)
    {
        for (int32 x = 0; x < FieldWidth; x++)
        {
            FieldData[y][x] = 0;
        }
    }

    // テスト用：左上に1、右下に2を配置
    //FieldData[0][0] = 1;
    //FieldData[19][9] = 2;

    PrintFieldLog();
	
    // 2. ウィジェットの生成と表示
    if (WidgetClass)
    {
        MyWidgetInstance = CreateWidget<UUserWidget>(GetWorld(), WidgetClass);
        if (MyWidgetInstance)
        {
            MyWidgetInstance->AddToViewport();

            // ウィジェットの中から "MyGridPanel" という名前の部品を探す
            MyGridPanel = Cast<UUniformGridPanel>(MyWidgetInstance->GetWidgetFromName(TEXT("MyGridPanel")));

            if (MyGridPanel)
            {
                PrintFieldLog();

            }
            else
            {
                // デバッグ用：見つからない場合のメッセージ
                UE_LOG(LogTemp, Error, TEXT("MyGridPanel NOT FOUND in Widget!"));
            }
        }
    }

}

void ATetrisField::PrintFieldLog()
{
    // 読みやすさのためにヘッダーを追加
    FString DebugString = TEXT("\n======= Tetris Field Data (10x20) =======\n");

    if (!MyGridPanel) return;

    MyGridPanel->ClearChildren();
    TextBlocks.Empty();

    for (int32 y = 0; y < FieldHeight; y++)
    {
        FString RowString = "";
        for (int32 x = 0; x < FieldWidth; x++)
        {
            // 数値を文字列に追加（空マスを . にするとより見やすいです）
            int32 Value = FieldData[y][x];
            RowString += (Value == 0) ? TEXT("0") : FString::Printf(TEXT("%d"), Value);



            // TextBlockを動的に生成
            // OuterをMyGridPanelにすることでメモリ管理を安定させます
            UTextBlock* NewText = NewObject<UTextBlock>(MyGridPanel);
            NewText->SetText(FText::FromString(TEXT("0")));

            // 重要：色を白に設定
            NewText->SetColorAndOpacity(FSlateColor(FLinearColor::White));

            // グリッドパネルに追加
            UUniformGridSlot* GridSlot = MyGridPanel->AddChildToUniformGrid(NewText, y, x);

            if (GridSlot)
            {
                GridSlot->SetHorizontalAlignment(HAlign_Center);
                GridSlot->SetVerticalAlignment(VAlign_Center);
            }

            TextBlocks.Add(NewText);

        }
        // 1行分を追加して改行
        DebugString += RowString + TEXT("\n");
    }
    DebugString += TEXT("==========================================");

    // 出力ログに白文字で表示
    UE_LOG(LogTemp, Log, TEXT("%s"), *DebugString);

    // 画面左上にも「ログを確認してください」と通知（確実な動作確認用）
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Check Output Log for Field Data!"));
    }
}

void ATetrisField::UpdateGridText(int32 Column, int32 Row, FString NewText)
{
    int32 Index = Row * 10 + Column;
    if (TextBlocks.IsValidIndex(Index))
    {
        TextBlocks[Index]->SetText(FText::FromString(NewText));
    }
}

// Called every frame
void ATetrisField::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATetrisField::InitializeMinoData()
{
    AllMinos.Empty();

    // --- Iミノ ---
    FMinoData I; I.MinoID = 1;
    I.Shape[1][0] = 1; I.Shape[1][1] = 1; I.Shape[1][2] = 1; I.Shape[1][3] = 1;
    AllMinos.Add(I);

    // --- Oミノ ---
    FMinoData O; O.MinoID = 2;
    O.Shape[1][1] = 2; O.Shape[1][2] = 2;
    O.Shape[2][1] = 2; O.Shape[2][2] = 2;
    AllMinos.Add(O);

    // --- Sミノ ---
    FMinoData S; S.MinoID = 3;
    S.Shape[1][1] = 3; S.Shape[1][2] = 3;
    S.Shape[2][0] = 3; S.Shape[2][1] = 3;
    AllMinos.Add(S);

    // --- Zミノ ---
    FMinoData Z; Z.MinoID = 4;
    Z.Shape[1][0] = 4; Z.Shape[1][1] = 4;
    Z.Shape[2][1] = 4; Z.Shape[2][2] = 4;
    AllMinos.Add(Z);

    // --- Jミノ ---
    FMinoData J; J.MinoID = 5;
    J.Shape[1][0] = 5;
    J.Shape[2][0] = 5; J.Shape[2][1] = 5; J.Shape[2][2] = 5;
    AllMinos.Add(J);

    // --- Lミノ ---
    FMinoData L; L.MinoID = 6;
    L.Shape[1][2] = 6;
    L.Shape[2][0] = 6; L.Shape[2][1] = 6; L.Shape[2][2] = 6;
    AllMinos.Add(L);

    // --- Tミノ ---
    FMinoData T; T.MinoID = 7;
    T.Shape[1][1] = 7;
    T.Shape[2][0] = 7; T.Shape[2][1] = 7; T.Shape[2][2] = 7;
    AllMinos.Add(T);
}