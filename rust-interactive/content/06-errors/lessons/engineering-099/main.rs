#[derive(Debug)]
struct ShownError;

struct SilentError;

fn main() {
    let ok: Result<i32, ShownError> = Ok(5);
    println!("result_unwrap={}", ok.unwrap());

    let failed: Result<i32, SilentError> = Err(SilentError);
    println!("unwrap_or={}", failed.unwrap_or(7));

    let none: Option<i32> = None;
    println!("option_unwrap_or={}", none.unwrap_or(3));
    let some: Option<i32> = Some(9);
    println!("option_unwrap={}", some.unwrap());
}
