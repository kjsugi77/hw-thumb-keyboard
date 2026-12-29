/*
 * スペースキーの下に足す「親指専用」自作キーボード（公開版）
 * 
 * 【プログラムの概要】
 * 通常のキーボードのスペースキー下部に取り付ける自作キーボードのプログラムです。
 * 11個のタクトスイッチ（D0～D10）を使用し、ホームポジションから手を動かさずに
 * 単独キー・長押し・同時押しによる多彩な入力操作を実現します。
 * 
 * 【ハードウェア構成】
 * - マイコン: Seeed Studio XIAO RP2040
 * - タクトスイッチ × 11個（D0～D10に接続）
 * - 通常キーボードのスペースキー下部に後付けして使用
 * - 各ピンは内部プルダウン抵抗（INPUT_PULLDOWN）を使用
 * - 対象環境: Windows / 日本語（JIS）配列キーボード
 * - ライセンス: CC BY-NC 4.0（非営利目的の利用・改造はクレジット表記で可、無断商用利用不可）
 * 
 * 【ピン設定について】
 * INPUT_PULLDOWN により、スイッチ未押下時は確実に LOW(0) を読み取り、
 * 押下時に HIGH(1) を検出します。チャタリングやノイズによる誤動作を抑え、
 * シンプルな配線で安定した入力が可能です。
 * 
 * 【ピン割り当て（2026年1月版）】
 * 
 * 基本キー操作：
 * - D2: →（右矢印）
 * - D3: ↓（下矢印）
 * - D4: ←（左矢印）
 * - D8: ↑（上矢印）
 * - D9: End
 * 
 * 記号入力（日本語入力の全角モードでもF8で半角に変換）：
 * - D0: 押した瞬間に半角の ) を入力。
 *       押し続けている間は確定せずに待機するため、通常キーボードのスペースキーや
 *       上下矢印キーで全角の ） や 」 や 】 など別の括弧候補へ変換できます。
 *       ボタンを離すと Enter で確定します。
 * - D1: 短押し（300ms未満）: '（Shift + 7 → 半角変換 → Enter確定）
 *       長押し（300ms以上）: "（Shift + 2 → 半角変換 → Enter確定）
 * - D10: 押した瞬間に半角の ( を入力。
 *        押し続けている間は確定せずに待機するため、通常キーボードのスペースキーや
 *        上下矢印キーで全角の （ や 「 や 【 など別の括弧候補へ変換できます。
 *        ボタンを離すと Enter で確定します。
 * 
 * 機能・特殊キー：
 * - D5: 字下げモード（200ms以上長押しで開始、離すと停止）
 *       「スペース2つ + ↓ + Home」を 0.4秒間隔で繰り返し実行
 * - D7: 短押し（500ms未満）: Home
 *       長押し（500ms以上）: Win + V（クリップボード履歴）
 * - D6: Ctrlキー（他のキーと同時押しでショートカット操作）
 *       単独・通常時: 左Ctrlキー
 *       D6 + D2: Win + →（ウィンドウを右半分に配置）
 *       D6 + D4: Win + ←（ウィンドウを左半分に配置）
 *       D6 + D8: 短押し Win + ↑（ウィンドウ最大化）
 *                長押し（500ms以上）Alt + F4（アプリ終了）
 *       D6 + D3: Alt + Tab（ウィンドウ切り替え）
 *       D6 + D7: Ctrl + PageUp
 *       D6 + D9: Ctrl + PageDown
 *       D6 + D10: {（半角変換）
 *       D6 + D0: }（半角変換）
 */

#include <Keyboard.h>

// キーボード操作の基本関数
struct Key {
  static void press(uint8_t key) { Keyboard.press(key); delay(50); }
  static void clear() { Keyboard.releaseAll(); }
  static void wait(int n) { delay(100 * n); }
  static void tap(uint8_t key) {
    Keyboard.press(key);
    delay(50);
    Keyboard.release(key);
    delay(100);
  }
  static void tapF8(uint8_t key) {
    Keyboard.press(key);
    delay(50);
    Keyboard.release(key);
    delay(100);

    Key::clear();
    Keyboard.press(KEY_F8);  // F8で半角に変換
    delay(50);
    Keyboard.release(KEY_F8);
    delay(100);
    Key::clear();
  }
};

// digitalRead() を短く書くための関数（デジタルピンの状態を読み取る）
inline bool pin(uint8_t p) { return digitalRead(p); }

void setup() {
  Keyboard.begin();
  pinMode(D0, INPUT_PULLDOWN);
  pinMode(D1, INPUT_PULLDOWN);
  pinMode(D2, INPUT_PULLDOWN);
  pinMode(D3, INPUT_PULLDOWN);
  pinMode(D4, INPUT_PULLDOWN);
  pinMode(D5, INPUT_PULLDOWN);
  pinMode(D6, INPUT_PULLDOWN);
  pinMode(D7, INPUT_PULLDOWN);
  pinMode(D8, INPUT_PULLDOWN);
  pinMode(D9, INPUT_PULLDOWN);
  pinMode(D10, INPUT_PULLDOWN);
}

// 長押し時間のカウンタ（単位：100ms）
int holdTime = 0;

// 字下げモード状態
bool indentModeActive = false;
unsigned long lastIndentTime = 0;
unsigned long d5PressTime = 0;

// D10 / D0 括弧入力モード状態フラグ
// 目的①: loop() が高速に繰り返される間に ( や ) が連続入力されるのを防ぐ（押した最初の1回だけ入力）
// 目的②: ボタンを離した瞬間を検知して Enter キーで確定する
bool d10ConvertMode = false;
bool d0ConvertMode = false;

void loop() {
  // 単独キー操作
  if (pin(D2)) Key::tap(KEY_RIGHT_ARROW);  // →
  if (pin(D3)) Key::tap(KEY_DOWN_ARROW);   // ↓
  if (pin(D4)) Key::tap(KEY_LEFT_ARROW);   // ←
  if (pin(D8)) Key::tap(KEY_UP_ARROW);     // ↑
  if (pin(D9)) Key::tap(KEY_END);          // End

  // D10: 押した瞬間に ( を半角入力。押し続け中は未確定のまま待機し、
  //      通常キーボードのスペース／矢印キーで他の括弧候補へ変換可能。離すと Enter 確定。
  if (pin(D10)) {
    if (!d10ConvertMode) {
      Key::press(KEY_LEFT_SHIFT);
      Key::tapF8('8');
      d10ConvertMode = true;
    }
  } else {
    if (d10ConvertMode) {
      Key::clear();
      Key::tap(KEY_RETURN);
      d10ConvertMode = false;
    }
  }

  // D0: 押した瞬間に ) を半角入力。押し続け中は未確定のまま待機し、
  //     通常キーボードのスペース／矢印キーで他の括弧候補へ変換可能。離すと Enter 確定。
  if (pin(D0)) {
    if (!d0ConvertMode) {
      Key::press(KEY_LEFT_SHIFT);
      Key::tapF8('9');
      d0ConvertMode = true;
    }
  } else {
    if (d0ConvertMode) {
      Key::clear();
      Key::tap(KEY_RETURN);
      d0ConvertMode = false;
    }
  }

  // D1: 短押し ' ／ 長押し "（入力後に Enter で確定）
  if (pin(D1)) {
    holdTime = 0;
    while (pin(D1)) {
      holdTime++;
      Key::wait(1);
      if (!pin(D1)) {
        Key::press(KEY_LEFT_SHIFT);
        Key::tapF8(holdTime < 3 ? '7' : '2');
        Key::clear();
        Key::tap(KEY_RETURN);
        break;
      }
    }
  }

  // D5: 字下げモード（200ms以上長押しで開始、離すと停止）
  unsigned long currentTime = millis();
  if (pin(D5)) {
    if (d5PressTime == 0) {
      d5PressTime = currentTime;
    }
    if (!indentModeActive && (currentTime - d5PressTime >= 200)) {
      indentModeActive = true;
      lastIndentTime = currentTime;
    }
  } else {
    d5PressTime = 0;
    if (indentModeActive) {
      indentModeActive = false;
      Key::clear();
    }
  }

  if (indentModeActive) {
    unsigned long now = millis();
    if (now - lastIndentTime >= 400) {
      Keyboard.print("  ");
      delay(100);
      Key::tap(KEY_DOWN_ARROW);
      Key::tap(KEY_HOME);
      lastIndentTime = now;
    }
  }

  // D7: 短押し Home ／ 長押し Win + V（クリップボード履歴）
  if (pin(D7)) {
    holdTime = 0;
    while (pin(D7)) {
      holdTime++;
      Key::wait(1);
      if (!pin(D7)) {
        if (holdTime < 5) {
          Key::tap(KEY_HOME);
        } else {
          Key::press(KEY_LEFT_GUI);
          Key::tap('v');
        }
        break;
      }
    }
  }

  // D6: Ctrlキー ＆ 同時押しショートカット
  while (pin(D6)) {
    Key::press(KEY_LEFT_CTRL);

    // 括弧記号
    if (pin(D10)) { Key::clear(); Key::tapF8('}'); }  // {
    if (pin(D0))  { Key::clear(); Key::tapF8('|'); }  // }

    // ページ・タブ移動
    if (pin(D7)) Key::tap(KEY_PAGE_UP);               // Ctrl + PageUp
    if (pin(D9)) Key::tap(KEY_PAGE_DOWN);             // Ctrl + PageDown

    // ウィンドウ配置（Win + 方向キー）
    if (pin(D2)) { Key::clear(); Key::press(KEY_LEFT_GUI); Key::tap(KEY_RIGHT_ARROW); }
    if (pin(D4)) { Key::clear(); Key::press(KEY_LEFT_GUI); Key::tap(KEY_LEFT_ARROW); }

    // ウィンドウ最大化 ／ 長押しでアプリ終了
    if (pin(D8)) {
      Key::clear();
      Key::press(KEY_LEFT_GUI);
      Key::tap(KEY_UP_ARROW);
      Key::clear();
      Key::wait(5);
      if (pin(D8)) {
        Key::press(KEY_LEFT_ALT);
        Key::tap(KEY_F4);
      }
    }

    // アプリケーション切り替え（Alt + Tab）
    if (pin(D3)) {
      Key::clear();
      Key::press(KEY_LEFT_ALT);
      Key::tap(KEY_TAB);
      while (pin(D6)) {
        if (pin(D3)) Key::tap(KEY_TAB);
      }
    }
  }

  Key::clear();
  holdTime = 0;
}
