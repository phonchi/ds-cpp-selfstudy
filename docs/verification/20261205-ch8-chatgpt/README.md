# 第 8 章：依 ChatGPT 對話「騎士巡邏複雜度比較」強化（2026-12-05）

內部紀錄，學生頁面不連到這裡。

## 來源與取捨
- 對話來源：使用者給的 chatgpt.com 分享連結，共 42 問。內容涵蓋騎士巡邏 O(k^N)、Warnsdorff、DFS 森林與括號性質、`priority_queue`、Dijkstra 的證明、複雜度與負邊、Prim 與有向圖、生成樹、左孩子右兄弟。
- 取捨方式：子代理先核對網站已涵蓋的內容，再請 Codex（Herdr pane，唯讀，job `75dd6063-8fb5-4b15-af6f-19a832e0abaa`）獨立審查，最後由使用者拍板：
  - 計畫 A＋B 照做。
  - Warnsdorff 加「排口試」類比。
  - 講義動畫一起改（見 `~/ds_cpp/Slides/build_20261205_ch8_dijkstra_visited/README.md` 第五輪）。
  - 驗證後直接 push。
- 複雜度維持講義的 $O((|V|+|E|)\log|V|)$，只補「push 不超過 |E|+1 次」作為推導；不另外提出更緊的 $O(V+E\log V)$。
- 不加：
  - 網站已有的內容：兩種 DFS 對照、DFS 森林、DFS 複雜度、生成樹定義、Prim 練習 2。
  - 舊 lazy 版遇負邊會補救：換成 visited 後已不成立。
  - 左孩子右兄弟：屬第 9 章。
- 7×7 的塗色句（互動元件說明）保留；5×5 的 13／12 論證放進 Warnsdorff 收合，顏色一律稱淺色／深色。

## 改動
- visited 殘留：
  - `graphs.html`：互動元件 `dijCode` 面板（新增 data-l 8、9）、JS 動畫（新的 `skip` 步驟）、「邊鬆弛」概念框。
  - `data/questions_zh/ch8.json` 的 Q5。
  - `data/flashcards_zh/ch8.json` 的過期項目字卡。
  - `graphs_figures.py` 的 dijkstraf 圖說。
  - `graphs_depth.py`：`(queuedDistance, key)` 改用 `currentKey` 說明。
- 對齊講義：
  - 節點數改成 $\frac{k^N-1}{k-1}$，補上 N 層的數法。
  - $8^{63}$ 註明是最深一層的上界，整棵樹寫 $O(8^N)$。
  - 「兩種 DFS 對照」加額外空間一列。
- 新增（補充）：
  - 括號性質的式子
  - `priority_queue` 三個模板參數
  - Dijkstra 正確性證明
  - 路由實務（OSPF／BGP）
  - 練習 1 的負邊追蹤
  - Warnsdorff 的平手、5×5 塗色、類比
  - Prim 與有向圖的反例
- `docs/verification/20261008-ch8/place_markers.py` 仍保留舊的 `dijCode` 文字。它是一次性的歷史腳本，不在重建流程裡，所以未改。

## 驗證（`run.log`）
- `ex1_negative_pq_parity.cpp`：用拿掉負權重 throw 的課程標頭跑練習 1 的圖。
  - 結果：A=0、B=2、C=7、D=4(B)、E=9、F=6、G=2(E)。
  - `priority_queue` 的取出順序是 (2,B)、(2,C)、(5,A)，`deque` 當容器可以編譯。
  - 5×5 棋盤有 13／12 格，$8^{63}\approx 7.846\times10^{56}$，從深色格 (0,1) 出發 `knightTour` 回傳 false。
- `widget_graph_header.cpp`＋`widget_anim_steps.js`：在互動圖的 6 個起點上，動畫最後的距離與 previous 都和標頭的 dijkstra 相同，每個 `codeLine` 都對得到面板上的 `data-l`。
- `check_browser.py`：在 1440／390 寬度下：
  - 展開 71 個收合、走完全部動畫（dijCtrl 37 步，行號檢查通過）、21 個 quiz。
  - 沒有溢出，也沒有頁面錯誤。
- `render_folds.py`：MathJax 沒有 merror，收合內沒有殘留未排版的 `$…$`。截圖在 `shots/`。
- 重建：`bash docs/verification/20261008-ch8/pipeline.sh`。
