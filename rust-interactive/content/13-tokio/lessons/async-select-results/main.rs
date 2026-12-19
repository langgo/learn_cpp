use std::future::ready;
type Report = Result<&'static str, &'static str>;
async fn keep_results() -> (Report, Report) {
    let mut left = ready::<Report>(Err("left"));
    let mut right = ready::<Report>(Err("right"));
    let mut left_result = None;
    let mut right_result = None;
    while left_result.is_none() || right_result.is_none() {
        tokio::select! {
            result = &mut left, if left_result.is_none() => left_result = Some(result),
            result = &mut right, if right_result.is_none() => right_result = Some(result),
        }
    }
    (left_result.unwrap(), right_result.unwrap())
}

#[tokio::main(flavor = "current_thread")]
async fn main() { let (left, right) = keep_results().await; println!("left={left:?} right={right:?}"); }
