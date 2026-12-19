use std::io::{self,Read,Write};
fn main() -> io::Result<()> {
    let mut text = String::new();
    io::stdin().lock().read_to_string(&mut text)?;
    let mut output = io::stdout().lock();
    writeln!(output, "bytes={}", text.len())?;
    output.flush()?;
    writeln!(io::stderr().lock(), "checked")?;
    Ok(())
}
