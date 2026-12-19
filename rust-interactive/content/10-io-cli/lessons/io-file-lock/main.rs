mod fixture;
use std::{fs::{self,File,OpenOptions,TryLockError},io::{self,Write}};
fn try_claim(file: &File) -> io::Result<bool> {
    match file.try_lock() {
        Ok(()) => Ok(true),
        Err(TryLockError::WouldBlock) => Ok(false),
        Err(TryLockError::Error(error)) => Err(error),
    }
}

fn demo(root:&std::path::Path) -> io::Result<()> {
    let path = root.join("held-report.txt");
    fs::write(&path, "old")?;
    let first = OpenOptions::new().read(true).append(true).open(&path)?;
    let mut second = OpenOptions::new().read(true).append(true).open(&path)?;
    first.try_lock()?;
    let busy = !try_claim(&second)?;
    println!("lock busy={busy} contents={}", fs::read_to_string(&path)?);
    drop(first);

    assert!(try_claim(&second)?);
    second.write_all(b"+new")?;
    second.unlock()?;
    println!("relocked=true contents={}", fs::read_to_string(&path)?);
    Ok(())
}

fn main()->io::Result<()>{fixture::run(demo)}
