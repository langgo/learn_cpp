use std::process::ExitCode;
fn main() -> ExitCode {
    let result = lesson::execute(
        std::env::args_os().skip(1),
        std::io::stdin().lock(),
        std::io::stdout().lock(),
    );
    match result {
        Ok(()) => ExitCode::SUCCESS,
        Err(error) => {
            eprintln!("wordfreq: {error}");
            ExitCode::FAILURE
        }
    }
}
