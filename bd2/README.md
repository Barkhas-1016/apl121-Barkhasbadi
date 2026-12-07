# APL121 Бие даалт №2 — Кофе шопын POS систем (Сэдэв №8)

**Гүйцэтгэсэн:** Ө.Бархасбадь (B26FA1305)  
**Тайлбар бичлэг:** *(Бичлэгээ хийсний дараа YouTube/OneDrive холбоосоо энд тавина)*

## 1. Төслийн санаа ба сэдэв сонголт
Бие даалт №1 дээр №7 «Тоо таах тоглоом» сэдвийг хийсэн боловч удирдамжийн дагуу тус сэдэв №2 дээр үргэлжлүүлэх боломжгүй тул **Сэдэв №8: Кофе шопын POS** сэдвийг шинээр сонголоо. Энэ программ нь кофе шопын бүтээгдэхүүний каталог хөтлөх, захиалга авах, нэрээр хайх, борлуулалтаар эрэмбэлэх, нийт орлогыг рекурсээр тооцох болон өгөгдлийг файлд хадгалах зориулалттай.

## 2. Компайл хийх ба ажиллуулах заавар
```bash
gcc main.c -o pos.exe
./pos.exe
```

## 3. Техникийн 9 шаардлагын хүснэгт
| № | Шаардлага | Хэрэгжүүлсэн функц / хэсэг |
|---|---|---|
| 1 | `struct` ба `struct`-ийн массив | `typedef struct { ... } Product;` болон `Product items[MAX_ITEMS]` |
| 2 | 5+ хэрэглэгчийн функц, `main` < 40 мөр | 10 функц прототиптэй, `main()` нь 28 мөр |
| 3 | `switch` + давталттай цэс | `main()` доторх `do-while` + `switch(choice)` |
| 4 | `string.h`-ийн 2+ функц | `strcspn`, `strlen`, `strcpy`, `strcmp`, `strstr` (`addProduct`, `searchByName`) |
| 5 | Хайлт ба эрэмбэлэлт | `searchByName()`, `sortBySold()` (Bubble sort) |
| 6 | Рекурсив функц | `calcTotalRevenueRec()` |
| 7 | Заагчаар өөрчлөх | `addProduct(Product list[], int *count)` болон массив дамжуулалт |
| 8 | Файл унших / хадгалах | `loadProducts()`, `saveProducts()` (`fopen`, `fscanf`, `fprintf`) |
| 9 | Буруу оролтод унахгүй | `readIntSafe()`, `readDoubleSafe()` |

## 4. Жишээ гаралт
```text
=== ULAANBAATAR BREW - COFFEE SHOP POS ===
1. Buteegdehuunii jagsaalt harah
2. Shine buteegdehuun nemeh
...
ID   Ner                  Angilal                Une Zaragdsan
---------------------------------------------------------------
101  Americano            Kofe               6500.00       24
102  Latte                Kofe               7500.00       35
```
