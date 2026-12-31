# スペースキーの下に足す「親指専用」自作キーボード

普段使っているキーボードの**スペースキー下部**に、11個のタクトスイッチ（`D0`〜`D10`）を後付けする自作キーボードです。  
マイコンは **Seeed Studio XIAO RP2040** を使用し、`96mm × 41mm` の専用プリント基板にまとめています。  
※ Windows・日本語（JIS）配列キーボード環境向けです。

![スペースキー下部への装着イメージ](images/attach-concept-diagram.png)

## 構成

```text
├── public_thumb_keyboard.ino         # 標準の最新スケッチ
├── hardware/
│   └── 11button_keyboard.kicad_pcb   # 専用プリント基板（KiCad）
└── images/
    ├── attach-concept-diagram.png    # 装着イメージ
    ├── cap-comparison-diagram.png    # タクトスイッチキャップ比較図
    ├── keymap-basic.png              # 単独・長押しのキー配置
    ├── keymap-ctrl.png               # D6同時押しのショートカット配置
    ├── photo-pcb-xiao.png            # 基板とマイコンの写真
    ├── photo-switch-legs.png         # 端子線カット比較
    └── photo-soldered-board.png      # はんだ付け完了基板
```

## キー配置・機能（`D0`〜`D10`）

### 単独・長押し
![単独・長押しのキー配置](images/keymap-basic.png)

### `D6`（Ctrl）同時押し
![D6同時押しのショートカット配置](images/keymap-ctrl.png)

| ピン | 単独押し | 長押し | `D6` 同時押し |
| :---: | :--- | :--- | :--- |
| `D6` | `Ctrl` | — | — |
| `D8` | `↑` | — | `Win + ↑`（最大化）／長押し `Alt + F4`（終了） |
| `D4` | `←` | — | `Win + ←`（左寄せ） |
| `D3` | `↓` | — | `Alt + Tab`（アプリ切替） |
| `D2` | `→` | — | `Win + →`（右寄せ） |
| `D7` | `Home` | `Win + V`（履歴） | `Ctrl + PageUp`（前タブ） |
| `D9` | `End` | — | `Ctrl + PageDown`（次タブ） |
| `D10` | `(` | 押し続け中は通常キー操作可 | `{` |
| `D0` | `)` | 押し続け中は通常キー操作可 | `}` |
| `D1` | `'` | `"` | — |
| `D5` | — | 字下げモード（離すと停止） | — |

- **長押し判定の目安**：`D5` = 200ms以上 ／ `D1` = 300ms以上 ／ `D7`・`D6+D8` = 500ms以上
- **`D10` / `D0` の動作**：押した瞬間に半角の `(` や `)` を入力します。押し続けている間は `Enter` 確定せずに待機するため、通常キーボードのスペースキーや上下矢印キーで、全角の `（` や `「` や `【` など別の括弧候補へ変換できます。ボタンを離すと `Enter` で確定します。

## 使い方・カスタマイズ方針（Fork推奨）

- **`main` ブランチ**：作者が実際に使っている標準・最新の1本のみを維持します。
- **自分専用のキー配置を作りたい方**：このリポジトリを **Fork（フォーク）** して、ご自身の環境に合わせて自由にカスタマイズ・公開してください。
- **Pull Request（PR）について**：人それぞれ好みのキー配置が異なるため、**各個人向けのキー配置変更の取り込み（PR）は原則行いません**。明らかな不具合修正などは、時間のある範囲で確認します。

## ライセンス

**CC BY-NC 4.0（表示 - 非営利 4.0 国際）**  
https://creativecommons.org/licenses/by-nc/4.0/deed.ja

- **非営利目的**であれば、作者名のクレジット表記を条件に自由に利用・改造・共有できます。
- **無断での商用利用（販売・有料配布など）は禁止**です。商用利用をご希望の場合は事前にご連絡ください。

## 関連リンク

- GitHub：https://github.com/kjsugi77/hw-thumb-keyboard
- ProtoPedia：https://protopedia.net/prototype/11376
- ポートフォリオ：https://kjsugi77.github.io/
