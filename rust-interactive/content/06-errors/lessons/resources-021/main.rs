#[derive(Debug)]
struct ExitError;
fn main() -> Result<(), ExitError> {
    let failed = false;
    if failed { return Err(ExitError); }
    println!("done");
    Ok(())
}
