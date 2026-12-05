from playwright.sync_api import sync_playwright
CHROME='/home/phonchi/.cache/ms-playwright/chromium-1243/chrome-linux64/chrome'
D='/home/phonchi/ds-cpp-selfstudy/docs/verification/20261205-ch8-chatgpt/shots'
T=['括號性質寫成式子','priority_queue 的三個模板參數','為什麼取出時距離就確定了','為什麼需要完整的地圖','實際執行練習 1 的圖','Warnsdorff 的直覺','兩種 DFS 對照','這些數字怎麼來的','Dijkstra 與 Prim 的差異']
with sync_playwright() as p:
    b=p.chromium.launch(executable_path=CHROME,args=['--no-sandbox']); pg=b.new_page(viewport={'width':1100,'height':900})
    pg.goto('file:///home/phonchi/ds-cpp-selfstudy/graphs.html',wait_until='networkidle'); pg.wait_for_timeout(4000)
    for i,t in enumerate(T):
        d=pg.locator('details',has=pg.locator('summary',has_text=t)).first
        d.locator(':scope > summary').click(); pg.wait_for_timeout(1500)
        d.scroll_into_view_if_needed(); d.screenshot(path=f'{D}/fold{i}.png')
    para=pg.locator('p',has_text='這個式子是這樣數的').first; para.screenshot(path=f'{D}/kn.png')
    print(pg.evaluate("()=>({merr:document.querySelectorAll('mjx-merror').length, raw:[...document.querySelectorAll('details[open] .gr-detail-body')].map(e=>e.innerText).filter(t=>/\\$[^$]+\\$/.test(t)).length})"))
