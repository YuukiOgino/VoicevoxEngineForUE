# VoicevoxEngineForUE

![GitHub](https://img.shields.io/github/license/y-chan/node-voicevox-engine)

[VOICEVOX ENGINE](https://github.com/VOICEVOX/voicevox_engine)の**非公式**UnrealEngine5対応プラグインです。<br/>
[ヒホ氏](https://github.com/Hiroshiba)が制作・公開されている、[VOICEVOX CORE](https://github.com/VOICEVOX/voicevox_core)を利用しています。

# 動作要件

## Windows

* UnrealEngine5.0～5.9
* Windows10以上
* VisualStudio2022もしくはJetBrains Rider

## Mac

* UnrealEngine5.2～5.9(Apple シリコン)
* 12.5 Monterey 以降
* XCode14.1～27.2もしくはJetBrains Rider

> [!NOTE]
> VOICEVOX NEMO COREは16がリリースされてないため、ver2.0以上から非対応になります。

> [!NOTE]
> Ver1.xで使用しているVOICEVOX CORE15.xはUE5.6からモデルデータの読み込みに必ず失敗してしまうため、Ver1.xを使用する場合はUE5.5以下を使用してください。<br/>
> ↓原因と思われる現象<br/>
> https://github.com/onnx/onnx/issues/6313<br/>
> https://github.com/Hiroshiba/vv_core_inference/issues/27

> [!NOTE]
> 5.4までXCode16以上はビルドが通りません。<br/>
> 過去バージョンは[Apple Developer](https://developer.apple.com/jp/xcode/resources/)にアクセスすれば入手できます。<br/>

> [!NOTE]
> MacでUE5.8、5.9はXCode26以上でないとビルドが通りません。

# プラグイン構成

VOICEVOXのマルチエンジン機能をUEで実現させるために、プラグインを以下のように構成しています。

- C++のみ
  - VoicevoxUECoreプラグイン
  - VoicevoxNativeCoreプラグイン
  - VoicevoxNativeCoreNemoプラグイン（NEMOを使用する場合、かつVer1.3のみ）

- Blueprint＋C++
  - VoicevoxUECoreプラグイン
  - VoicevoxEngineプラグイン
  - VoicevoxNativeCoreプラグイン
  - VoicevoxNativeCoreNemoプラグイン（NEMOを使用する場合、かつVer1.3のみ）

## VoicevoxUECoreプラグイン

- VOICEVOX COREをUEで使用するための共通プラグインです。
- VOICEVOXをUEで使用するためのクラスが一通り入っています。
  - VOICEVOX CORE及びVOICEVOX NEMO COREのAPIにアクセスするSubsystem
  - AudioQueryを編集するWidgetの基礎クラス（C++）とWidget Blueprint
  - AudioQueryをUEで使用するためのアセットクラス
- 他のプラグインは全てVoicevoxUECoreプラグインに依存するように作られています。

## VoicevoxEngineプラグイン

- Blueprint、及びAudioQueryを編集するEditor Utility Blueprintがまとめられたプラグインです。
- Blueprintを使用したい、もしくはエディターを利用したい場合に有効にしてください。

> [!NOTE]
> エディター機能はα版であり、全ての値を編集することはできません。<br/>
> VOICEVOXのエンジン機能はプラグインに持たせていません。

## VoicevoxNativeCoreプラグイン

- VOICEVOX COREライブラリを読み込むためのプラグインです。
- VOICEVOX CORE製品版をこのフォルダに配置します。

## VoicevoxNativeCoreNemoプラグイン

- VOICEVOX NEMO COREライブラリを読み込むためのプラグインです。
- VOICEVOX製品版におけるプラグイン機能を再現しています。
- Ver1.3のみ使用可能です。
- VOICEVOX NEMO CORE製品版をこのフォルダに配置します。
  - COREで共通使用する動的ライブラリ及びOpenJtakはVoicevoxNativeCoreプラグインで行っています。
  - 上記仕様のため、VoicevoxNativeCoreNemoプラグイン単体では動作しません。

# プラグイン使用準備

VOICEVOX COREのReadMEに従って、CPUモード、もしくはGPUモードの動作に必要なライブラリを取得します。

> [!NOTE]
> v2.4は以下のVOICEVOX COREライブラリで開発しました。<br/><br/>
> [VOICEVOX CORE 0.16.4](https://github.com/VOICEVOX/voicevox_core/releases/tag/0.16.4)<br/><br/>
> v1.3は以下のVOICEVOX COREライブラリで開発しました。<br/><br/>
> [VOICEVOX CORE 0.15.7](https://github.com/VOICEVOX/voicevox_core/releases/tag/0.15.7)<br/>
> [VOICEVOX NEMO CORE 0.15.0](https://github.com/VOICEVOX/voicevox_nemo_core/releases/tag/0.15.0)<br/>

## VOICEVOX CORE、Open JTalk、ONNX Runtimeの取得

v1.0以上の場合、各プラグインのREADMEに詳しい説明を記載したので、そちらを見てください。

[Windows VOICEVOX CORE設置場所のReadME](https://github.com/YuukiOgino/VoicevoxEngineForUE/blob/main/Plugins/VoicevoxNativeCore/Source/ThirdParty/VoicevoxCore/x64/README.md)<br/>
[Windows VOICEVOX NEMO CORE設置場所のReadME](https://github.com/YuukiOgino/VoicevoxEngineForUE/blob/main/Plugins%20ver1.3/VoicevoxNativeCoreNemo/Source/ThirdParty/VoicevoxCoreNemo/x64/README.md)

[Mac VOICEVOX CORE設置場所のReadME](https://github.com/YuukiOgino/VoicevoxEngineForUE/blob/main/Plugins/VoicevoxNativeCore/Source/ThirdParty/VoicevoxCore/osx/README.md)<br/>
[Mac VOICEVOX NEMO CORE設置場所のReadME](https://github.com/YuukiOgino/VoicevoxEngineForUE/blob/main/Plugins%20ver1.3/VoicevoxNativeCoreNemo/Source/ThirdParty/VoicevoxCoreNemo/osx/README.md)

<details>
<summary>v0.2～0.6の場合</summary>
  
[VOICEVOX COREライブラリ](https://github.com/VOICEVOX/voicevox_core)を取得、適当なフォルダに展開してください。<br/>

※v0.6は[VOICEVOX CORE 0.14.6](https://github.com/VOICEVOX/voicevox_core/releases/tag/0.14.6)を元に開発しました。

次に[Open JTalk から配布されている辞書ファイル](https://sourceforge.net/projects/open-jtalk/files/Dictionary/open_jtalk_dic-1.11/open_jtalk_dic_utf_8-1.11.tar.gz/download?use_mirror=jaist) をダウンロードして、上記コアライブラリを展開したディレクトリに展開してください。

VOICEVOX CORE 0.14.6はONNX Runtimeが含まれているため、別途ダウンロードする必要はありません。<br/>
※MacはONNX Runtimeは不要です。

<details>
<summary>v0.1の場合</summary>
  
  v0.1は[VOICEVOX CORE 0.13.2](https://github.com/VOICEVOX/voicevox_core/releases/tag/0.13.2)を元に開発しました。
  
  v0.1で使用するVOICEVOX CORE 0.13.2はONNX Runtimeが同梱されていません。<br/>
  [ONNX Runtime](https://github.com/microsoft/onnxruntime/releases/tag/v1.13.1)をダウンロード、上記コアライブラリを展開したディレクトリに展開してください。
</details> 

</details> 

## プラグインへ展開

v1.0以上の場合、各プラグインのREADMEに詳しい説明を記載したので、そちらを見てください。

[Windows VOICEVOX CORE設置場所のReadME](https://github.com/YuukiOgino/VoicevoxEngineForUE/blob/main/Plugins/VoicevoxNativeCore/Source/ThirdParty/VoicevoxCore/x64/README.md)<br/>
[Windows VOICEVOX NEMO CORE設置場所のReadME](https://github.com/YuukiOgino/VoicevoxEngineForUE/blob/main/Plugins%20ver1.3/VoicevoxNativeCoreNemo/Source/ThirdParty/VoicevoxCoreNemo/x64/README.md)
 
[Mac VOICEVOX CORE設置場所のReadME](https://github.com/YuukiOgino/VoicevoxEngineForUE/blob/main/Plugins/VoicevoxNativeCore/Source/ThirdParty/VoicevoxCore/osx/README.md)<br/>
[Mac VOICEVOX NEMO CORE設置場所のReadME](https://github.com/YuukiOgino/VoicevoxEngineForUE/blob/main/Plugins%20ver1.3/VoicevoxNativeCoreNemo/Source/ThirdParty/VoicevoxCoreNemo/osx/README.md)

<details>
<summary>v0.6以下の場合</summary>

展開したCOREライブラリを、以下のフォルダに配置してください。

* Windows

```
Plugins\VoicevoxEngine\Source\ThirdParty\VoicevoxCore\x64
```

* Mac

```
Plugins\VoicevoxEngine\Source\ThirdParty\VoicevoxCore\osx
```

<br/>
※格納例（v0.2以降）<br/>

![image](https://github.com/YuukiOgino/VoicevoxEngineForUE/assets/10606646/f1642b28-a431-4b68-96c7-f36c08cab38b)

<details>
<summary>v0.1の場合</summary>

```
Plugins\VoicevoxEngine\Source\ThirdParty\VoicevoxCore\x64\VoicevoxCore  
```    
※格納例（v0.1）  
  
![image.png](https://qiita-image-store.s3.ap-northeast-1.amazonaws.com/0/104377/33be4503-896f-3d38-d27c-0ce3cab73ea4.png)
</details> 

上記COREライブラリ展開済みのPluginフォルダを、プロジェクトフォルダに配置してください。

</details> 

## Windows

uprojectファイルを右クリックして『**Generate Visual Studio project files**』を選択し、sln作成をしてください。<br/>
あとはuprojectを起動してビルドが通れば成功です。

## Mac

GenerateProjectFiles.shをターミナルから実行してください。

- コマンド例
```
sh "/Users/Shared/Epic Games/UE_5.2/Engine/Build/BatchFiles/Mac/GenerateProjectFiles.sh" -project="/Users/yukiogino/Documents/VoicevoxEngineForUE/Sample/VoicevoxEngineSample.uproject" -game
```

生成した.xcworkspaceファイルを起動後、Runを実行してUEのエディターが起動すれば成功です。



# 各クラスについて

[ver2.0はZennに記事を公開しています。](https://zenn.dev/yuukiogino/articles/8159c04cc86f48)

ver1.3に関してはVOICEVOX NEMO CORE以外では使用しないため、クラス説明に関してはソースコードで確認をお願いします。

基本的にUVoicevoxCoreSubsystemを経由して各COREライブラリのAPIにアクセスします。

```
const TArray<uint8> OutputWAV = GEngine->GetEngineSubsystem<UVoicevoxCoreSubsystem>()->RunTextToSpeech(SpeakerType, Message, bRunKana, bEnableInterrogativeUpspeak);
```

v1.2で追加されたリップシンクコンポーネントは以下の記事を御覧ください。<br/>
[VoicevoxEngine For UE リップシンクコンポーネント](https://zenn.dev/yuukiogino/articles/6506b5a134cee7)

![Sample1](https://github.com/user-attachments/assets/3999829a-e1ba-4647-b234-3c0fd30f89d4)
<br/> © 2025 arayz. All rights reserved.

<details>
<summary>v0.1の場合</summary>

[Qiitaに記事を公開しています](https://qiita.com/YuukiOgino/items/bc3ab31de4b1d0689625)ので、そちらを見てください。

</details> 

# 現在判明している不具合

- ~~UE5.6からmodelフォルダにある各binファイルの読み込みに失敗してしまう。~~（解決済）
  - ~~以下のissuesに対応方法が書かれていますが、検証していないので動作保証はしません。~~
    - ~~https://github.com/Hiroshiba/vv_core_inference/issues/27~~
  - VOICEVOX CORE 0.16.0以上で修正されたため、ver2.0以上であれば正常に動作します。（v2.0）

- ~~COREのAPIを非同期で行った場合、特にRunTextToSpeechからの戻りを待たずにプレイ終了したり、続けてRunTextToSpeechを実行するとクラッシュします。~~（解決済）
  - 修正しました。（v1.2）

- ~~パッケージングを行うとOpen JTalkフォルダとmodelフォルダのコピーが失敗します。~~（解決済）
  - 修正しました。（v0.3）

- ~~GPUモードに対応したCOREライブラリでGPUに切り替えるとエラー、もしくはクラッシュする~~（解決済）
  - VOICEVOX CORE 0.14.4以上にアップデートしたところ発生しなくなりました。

# 利用規約
VOICEVOX Engine for UE5の利用規約は[VOICEVOXのホームページに記載された利用規約](https://voicevox.hiroshiba.jp/term)を継承するため、利用前に必ず一読してください。<br/>
各スピーカーモデルのライセンスは[VOICEVOX公式ホームページのキャラクター一覧](https://voicevox.hiroshiba.jp/)を参照してください。

# 問い合わせに関して
VOICEVOX Engine for UE5プラグインに関して質問があれば、[X](https://x.com/YuukiOgino)で聞いてもらうか、[Qiitaのコメント欄](https://qiita.com/YuukiOgino/items/bc3ab31de4b1d0689625)、及び[issue](https://github.com/YuukiOgino/VoicevoxEngineForUE/issues)に記載してください。

※VOICEVOX CORE作者のヒホ氏、VOICEVOX公式Twitterアカウント及びVOICEVOX ホームページで、VOICEVOX Engine for UE5プラグインの問い合わせをしないようにお願いいたします。

# スペシャルサンクス

- arayz (株式会社アレイズ)様
  - http://arayz.co.jp/
  - リップシンク実装にあたり「あれいずちゃん」の3Dモデルをお借りしました。

# ライセンス
VOICEVOX ENGINEのライセンスを継承し、LGPL v3と、ソースコードの公開が不要な別ライセンスのデュアルライセンスとなります。

# 更新履歴

- 2026/12/16
  - 2.4 UE5.9対応。不具合修正。
- 2026/11/14
  - 2.3 中規模のアップデートを実施。以下、更新内容要約。<br/>・VOICEVOX CORE 0.16.4対応。<br/>・ユーザー辞書のAPIを一部修正。<br/>・ユーザー辞書のアセットを追加。<br/>・ソング機能のAPIを追加。
- 2026/11/04
  - 2.2 UE5.8対応、CUDA版のパッケージングが失敗する不具合修正、Macで一部ライブラリの読み込みに失敗してしまう不具合修正。
- 2026/11/03
  - 2.1 VOICEVOX CORE 0.16.0 CUDA版の対応が漏れていたため、修正。
- 2026/11/03
  - 2.0 大型アップデートを実施。以下、更新内容要約。<br/>・VOICEVOX CORE 0.16.0対応。<br/>・UE5.6対応。<br/>・UE5.7対応。<br/>・メニュー追加。<br/>・ユーザー辞書対応。
- 2025/07/31
  - 1.3 パッケージングができない不具合を修正。
- 2025/06/29
  - 1.2 リップシンクの実行コードをVoicevoxClientSharpを元に大幅リニューアル、リップシンク用のコンポーネントを追加
- 2024/12/05
  - 1.1 UE5.5対応。不具合修正。
- 2024/11/28
  - 1.0 大型アップデートを実施。以下、更新内容要約。<br/>・VOICEVOX NEMO CORE対応。<br/>・マルチCORE対応。<br/>・UE5.4対応。<br/>・破棄したLatentノードを名前を変更して復活。<br/>・VOICEVOXのAPIアクセスをUtilからSubsystemへ移行、それに伴う破壊的変更を実施。<br/>・エディターに読み方のテキストボックスを追加。
- 2024/08/11
  - 0.6 VOICEVOX CORE 0.14.6対応。(新規モデルデータ追加対応) 不具合修正。簡易的なエディタ機能実装
- 2024/01/10
  - 0.5 一部Enumのエディタ表示名を日本語化。中品質のリップシンクが可能なデータリストを取得する関数を追加。
- 2024/01/09
  - 0.4 VOICEVOX CORE 0.14.5対応。(新規モデルデータ追加対応)
- 2023/10/06
  - 0.3 パッケージングでOpen JTalkフォルダとmodelフォルダのコピーが失敗する原因を修正。修正により、MacでXCodeのプロジェクトが正常に生成できるようになりました。
- 2023/08/10
  - 0.2 VOICEVOX CORE 0.14.4対応。Mac対応。一部APIの破壊的変更を実施。
- 2022/12/01
  - 0.1 公開バージョン

---

- リップシンクの実装にあたり、以下のコードを参考にしました。
  - https://github.com/TORISOUP/VoicevoxClientSharp/blob/master/VoicevoxClientSharp.Unity/Assets/VoicevoxClientSharp.Unity/Runtime/VRM/VoicevoxVrmLipSyncPlayer.cs
- Copyright © 2024 TORISOUP 
- MITライセンス全文
  - https://opensource.org/licenses/mit-license.php
