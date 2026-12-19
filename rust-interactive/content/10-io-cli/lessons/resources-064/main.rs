mod fixture;
use std::{fs, io, path::Path};

#[cfg(unix)]
fn copy_report(source: &Path, destination: &Path) -> io::Result<u64> {
    use std::os::unix::fs::MetadataExt;

    let original = fs::metadata(source)?;
    match fs::metadata(destination) {
        Ok(other) => {
            if original.dev() == other.dev() && original.ino() == other.ino() {
                return Err(io::Error::new(io::ErrorKind::InvalidInput, "same file"));
            }
        }
        Err(error) if error.kind() == io::ErrorKind::NotFound => {}
        Err(error) => return Err(error),
    }
    fs::copy(source, destination)
}

#[cfg(unix)]
fn demo(root:&Path) -> io::Result<()> {
    let source = root.join("report.txt");
    let alias = root.join("same-report.txt");
    fs::write(&source, "daily")?;
    fs::hard_link(&source,&alias)?;

    let result = copy_report(&source,&alias).map_err(|error| error.kind());
    assert!(result.is_err());
    println!("shared={result:?} contents={}", fs::read_to_string(&alias)?);

    let archive = root.join("archive.txt");
    let count = copy_report(&source,&archive)?;
    println!("copied={count} contents={}", fs::read_to_string(&archive)?);
    let invalid = copy_report(&source, &source.join("child")).unwrap_err();
    println!("bad_parent={:?}", invalid.kind());
    Ok(())
}

#[cfg(not(unix))]
fn main() {
    println!("本节需要 Unix 文件元数据接口");
}

#[cfg(unix)] fn main()->io::Result<()>{fixture::run(demo)}
