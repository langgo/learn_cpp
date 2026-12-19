use std::{fs, io, path::{Path, PathBuf}};
// 只取得 create_dir 成功建立的目录，不复用或预删已有路径。
pub fn run(work: impl FnOnce(&Path) -> io::Result<()>) -> io::Result<()> {
    let parent = std::env::current_dir()?;
    let mut owned: Option<PathBuf> = None;
    for index in 0..32 {
        let path = parent.join(format!("rust-io-demo-{}-{index}", std::process::id()));
        match fs::create_dir(&path) {
            Ok(()) => { owned = Some(path); break; }
            Err(error) if error.kind() == io::ErrorKind::AlreadyExists => continue,
            Err(error) => return Err(error),
        }
    }
    let root = owned.ok_or_else(|| io::Error::new(io::ErrorKind::AlreadyExists, "fixture candidates occupied"))?;
    let result = work(&root);
    let cleanup = fs::remove_dir_all(&root);
    // 原任务失败时仍检查并报告清理失败；不让清理替换最先的任务错误。
    match (result, cleanup) {
        (Err(error), Err(cleanup)) => { eprintln!("fixture cleanup: {cleanup}"); Err(error) }
        (Err(error), Ok(())) => Err(error),
        (Ok(()), result) => result,
    }
}
