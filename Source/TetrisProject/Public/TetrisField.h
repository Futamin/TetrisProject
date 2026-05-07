// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Blueprint/UserWidget.h"
#include "Components/UniformGridPanel.h"
#include "Components/TextBlock.h"
#include "TetrisField.generated.h"

class UUniformGridPanel;
class UTextBlock;

// ミノの形状データを保持する構造体
struct FMinoData
{
	// 4x4の範囲で形状を定義 (0:空, 1:ブロック)
	int32 Shape[4][4];
	// ミノの識別番号や色などを追加してもOK
	int32 MinoID;

	// デフォルトコンストラクタ（空のミノで初期化）
	FMinoData()
	{
		MinoID = 0;
		for (int32 y = 0; y < 4; y++)
			for (int32 x = 0; x < 4; x++)
				Shape[y][x] = 0;
	}
};

UCLASS()
class TETRISPROJECT_API ATetrisField : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATetrisField();

	static const int32 FieldWidth = 10;
	static const int32 FieldHeight = 20;
	static const int32 TileSize = 16;

	// 盤面データ（0: 空, 1: ブロック など）
	int32 FieldData[FieldHeight][FieldWidth];

	// 盤面をログに出力する関数
	void PrintFieldLog();

	// エディタで Widget Blueprint を指定するための変数
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> WidgetClass;

	// 生成されたウィジェットの保持
	UPROPERTY()
	UUserWidget* MyWidgetInstance;

	// 7種類のミノデータを格納する配列
	TArray<FMinoData> AllMinos;

	// ミノデータを初期化する関数
	void InitializeMinoData();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// ブループリント側のUniformGridPanelと紐付けます
	//UPROPERTY(meta = (BindWidget))
	//UUniformGridPanel* MyGridPanel;

	// ポインタとして保持（BindWidgetは使わず、生成時に取得する）
	UPROPERTY()
	UUniformGridPanel* MyGridPanel;

	// テキストブロックを保持する配列（後で値を書き換える用）
	UPROPERTY()
	TArray<UTextBlock*> TextBlocks;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// 特定の座標の数字を更新する関数
	UFUNCTION(BlueprintCallable)
	void UpdateGridText(int32 Column, int32 Row, FString NewText);

};
