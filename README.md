# InkFlash

Thiết bị học flashcard bỏ túi chạy offline trên **ESP32-S3**, màn hình e-ink 3.7" (416×240, UC8253), 2 nút bấm vật lý, tối ưu năng lượng theo mô hình **wake session** và deep sleep.

## Bối cảnh hệ thống (C4 Level 1)

```mermaid
flowchart LR
    User["Người dùng (2 nút bấm + E-ink + Audio)"] <--> Device["InkFlash Firmware (ESP32-S3 / ESP-IDF v6.1)"]
    Power["Pin LiPo / USB-C"] --> Device
    Figma["Figma (1-bit Pixel UI)"] -->|tools/figma2ink.py| Device
    Host["PC Host Test (GCC + Unity)"] <-->|test/host| Device
    Camera["Camera / iPhone (Vision Test)"] -->|tools/vision_test| Device
```

## Cấu trúc tài liệu (Kiến trúc 3 tầng)

- **Kiến trúc tổng thể & bảng component tự sinh:** [docs/architecture.md](docs/architecture.md)
- **Yêu cầu sản phẩm:** [docs/requirements.md](docs/requirements.md)
- **Nhật ký quyết định kiến trúc (ADR):** [docs/decisions.md](docs/decisions.md)
- **Mục tiêu chất lượng & số đo phần cứng (BB0):** [docs/benchmarks.md](docs/benchmarks.md)
- **Quy ước viết docs 3 tầng & drift gate:** [docs/writing-docs.md](docs/writing-docs.md)
- **Tài liệu tự sinh từ code:** [docs/generated/api-index.md](docs/generated/api-index.md), [docs/generated/status.md](docs/generated/status.md), [docs/generated/visuals-status.md](docs/generated/visuals-status.md)
- **Hướng dẫn cho Agent:** [AGENTS.md](AGENTS.md) · [CLAUDE.md](CLAUDE.md) · [docs/AGENT-DOCS-MIGRATION.md](docs/AGENT-DOCS-MIGRATION.md)

## Lệnh nhanh (Terminal ESP-IDF v6.1)

```powershell
# Đồng bộ bảng docs tự sinh và trạng thái sơ đồ HTML
python tools/sync_docs.py --apply

# Kiểm tra quy ước code, thuật ngữ, link docs và drift gate
python tools/check.py --diff

# Build & kiểm tra toàn bộ (check + host test + renderer + templates + firmware)
python tools/build_all.py
```
