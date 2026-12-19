use std::{error::Error, io};

fn load(text: &str) -> Result<i32, Box<dyn Error>> {
    if text.is_empty() {
        return Err(io::Error::new(io::ErrorKind::InvalidInput, "empty").into());
    }
    Ok(text.parse::<i32>()?)
}

fn retry(error: &(dyn Error + 'static)) -> bool {
    error.downcast_ref::<io::Error>()
        .is_some_and(|e| e.kind() == io::ErrorKind::TimedOut)
}

fn main() {
    let error = load("bad").expect_err("invalid input");
    println!("error={error}");
    let timeout = io::Error::new(io::ErrorKind::TimedOut, "later");
    let denied = io::Error::new(io::ErrorKind::PermissionDenied, "later");
    println!("timeout={} denied={}", retry(&timeout), retry(&denied));
}
