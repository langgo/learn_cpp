use std::io::ErrorKind;
fn backup() -> Result<i32, ErrorKind> {
    println!("backup evaluated");
    Ok(10)
}
fn main() {
    let kind = ErrorKind::NotFound;
    for first in [Ok(8), Err(kind)] {
        let broad = first.or(backup());
        let mut calls = 0;
        let recovered: Result<i32, String> = first.or_else(|error| {
            calls += 1;
            if error == ErrorKind::NotFound { Ok(10) }
            else { Err(format!("{error:?}")) }
        });
        println!("input={first:?}; or={broad:?}; or_else={recovered:?}; calls={calls}");
    }
    let failed: Result<i32, &str> = Err(ErrorKind::NotFound).or(Err("backup failed"));
    println!("failed={failed:?}");
}
