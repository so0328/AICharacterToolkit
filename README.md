# C.U.B.E. (Contextual Utility-Based Engine)

Unreal Engine 5 / C++ で開発しているキャラクターAI開発基盤プロトタイプです。
設計思想やアーキテクチャの詳細は別資料（簡易版・詳細版）に記載しているため、本READMEではソースコードの構成のみ記載します。

## 開発環境
- Unreal Engine 5.3.2
- Visual Studio 2022 (C++)

## ディレクトリ構成

```text
Source/
├── AICharacterToolkit/        # ランタイムモジュール
│   ├── Public/
│   │   ├── AnimNotifyState/   # 攻撃判定トレース等
│   │   ├── BTService/         # 思考評価・Hex空間トラッキング
│   │   ├── BTTask/            # 移動・動的BT実行・行動後処理
│   │   ├── Interface/         # 戦闘・状態変化インターフェース
│   │   ├── Purpose/           # 長期目的（Will）の実装
│   │   └── Widget/            # 空間情報可視化Widget
│   └── Private/
└── AICharacterToolkitEditor/  # エディタ拡張モジュール
    ├── Public/
    └── Private/
```

## 主要クラス

### 思考・意思決定
- `BTService_CUBE_EvaluateActions` : 手札の評価、規範（Norm02/07）の適用、動的サブツリー注入
- `CUBEActionManagerComponent` : 基本・装備・環境（Push）アクションの手札管理（`ActiveActionDeck`）
- `CUBEAIController` : 短期記憶（`ActiveMemories`）と行動履歴（`ExpLog`）の管理
- `CUBEWillComponent` / `CUBEPurposeBase` : 評価値が閾値を下回った際の長期目的（探索等）の発行

### 環境・空間メモリ・知覚
- `CUBEHexNavigatorSubsystem` : Hexグリッド単位で空間の事実データ（FactMatrix）を管理
- `CUBEFactEmitterComponent` / `CUBEFEObject` : 空間への事実拡散と、接近したAIへのアクションPush通知
- `CUBEQualiaSensorComponent` : 視界内の物理タグを個体ごとの辞書（`PerceptionMap`）で主観タグへ変換
- `BTService_CUBE_HexTracker` : 移動時の周辺Hexマス情報の取得・更新
- `CUBEHexFootprintComponent` : キャラクターの移動軌跡（足跡）を空間メモリへ書き込み
- `CUBEStateChangeSubsystem` : 行動による対象への状態変化処理

### 実行・キャラクター本体
- `CUBECharacter` : DataAssetから外見・装備・初期行動を初期化するキャラクター基底
- `BTTask_CUBE_ContinuousHexMove` : Hex空間の危険タグ等を避けながら経路更新する移動タスク（Norm05）
- `BTTask_CUBE_ClearActionState` : 行動終了時の状態クリアと行動履歴（`ExpLog`）への記録
- `BTTask_CUBE_PlayDictionaryMontage` : `CUBEBodyTypeDataAsset` の辞書から装備タグに応じたモンタージュ再生

### データ定義（DataAsset / 設定）
- `CUBECharacterData` : 外見・性格パラメータ・規範（Norms）・翻訳辞書等の個体定義
- `CUBEActionDefinition` : スコア・条件タグ・専用BTをまとめたアクション定義
- `CUBEFEObjectData` : 環境オブジェクトのアフォーダンス条件・拡散する事実タグ定義
- `CUBEEquipmentDataAsset` / `CUBEBodyTypeDataAsset` : 装備品および骨格・アニメーション辞書定義
- `CUBESettings` : 基盤全体のプロジェクト設定

### デバッグ・可視化・エディタ拡張
- `CUBEThoughtLoggerSubsystem` : 思考スコアのJSON Linesログ出力
- `CUBEVirtualEmulatorComponent` : 任意アクションのスコア上書きによる単体検証
- `CUBEThoughtVisualizerComponent` / `CUBEHexSpaceVisualizer` / `CUBEFactScapeWidget` : 思考スコア・空間メモリの可視化
- `CUBETool_CharacterGenerator` / `CUBETool_ObjectGenerator` / `CUBETool_DataQuery` : DataAssetの作成・参照支援ツール（`AICharacterToolkitEditor`）