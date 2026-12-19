# 写出限制起始练习

此目录是未完成的 Cargo 项目。
只修改 src/lib.rs 的 write_rows 中当前错误处；其他函数提供已完成的上下文。

提示：用 rows.truncate(limit) 限制行数，再用 writeln!(output, "{word} {count}") 逐行写出。

在本starter目录执行 `cargo test --test contract -- --test-threads=1`；若在课节根目录执行，使用 `cargo test --manifest-path starter/Cargo.toml --test contract -- --test-threads=1`。正式 src 与 tests 文件提供完整正确实现；先独立完成起始项目再比较。

契约：wordfreq [--top N] [FILE]；UTF-8 文本；按空白分词及 to_lowercase；次数降序、词序升序；错误写 stderr 并失败。

全部输入是本题固定小样本；参数/读取失败不输出词行，写入失败可能已有前缀，诊断与退出状态仍需报告。
