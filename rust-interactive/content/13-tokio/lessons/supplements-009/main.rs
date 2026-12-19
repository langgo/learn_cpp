async fn work() -> Result<u32, &'static str> { Err::<u32, &str>("bad input") }
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let task = tokio::spawn(work());
    match task.await {
        Ok(Ok(value)) => println!("完成={value}"),
        Ok(Err(error)) => println!("计算错误={error}"),
        Err(error) => println!("任务panic={} cancelled={}", error.is_panic(), error.is_cancelled()),
    }
}
