#[cfg(unix)]
fn show_paths(case: &std::path::Path) -> std::io::Result<()> {
    use std::{fs, os::unix::fs::symlink};

    fs::create_dir_all(case.join("a/inner"))?;
    fs::create_dir_all(case.join("b/inner"))?;
    fs::write(case.join("a/report"), b"A\n")?;
    fs::write(case.join("b/report"), b"B\n")?;
    symlink("../b/inner", case.join("a/link"))?;

    let supplied = case.join("a/link/../report");
    let resolved = fs::canonicalize(supplied)?;
    println!("input={:?}", fs::read_to_string(&resolved)?);
    println!("lexical={:?}", fs::read_to_string(case.join("a/report"))?);
    println!("absolute={} resolved_is_b={}",
        resolved.is_absolute(), resolved == fs::canonicalize(case.join("b/report"))?);
    println!("missing={:?}", fs::canonicalize(case.join("missing")).unwrap_err().kind());
    Ok(())
}

#[cfg(unix)]
fn main() -> std::io::Result<()> {
    use std::{env, fs, io, process};

    // 每次占用一个新目录，只清理本次运行创建的文件。
    let mut case=None;
    for suffix in 0..32 {
        let path=env::temp_dir().join(format!("rust-path-{}-{suffix}",process::id()));
        match fs::create_dir(&path){
            Ok(())=>{case=Some(path);break;}
            Err(e) if e.kind()==io::ErrorKind::AlreadyExists=>continue,
            Err(e)=>return Err(e),
        }
    }
    let case=case.ok_or_else(||io::Error::new(io::ErrorKind::AlreadyExists,"fixture candidates occupied"))?;
    let result = show_paths(&case);
    let cleanup = fs::remove_dir_all(case);
    if let Err(e)=&cleanup{eprintln!("fixture cleanup: {e}");}
    result.and(cleanup)
}

#[cfg(not(unix))]
fn main() {
    println!("requires Unix");
}
