tokio::task_local! { static REQUEST: u32; }
#[tokio::main(flavor = "current_thread")]
async fn main() {
    REQUEST.scope(17, async {
        println!("parent={}", REQUEST.with(|value| *value));
        let child = tokio::spawn(async { REQUEST.try_with(|value| *value).ok() });
        println!("child={:?}", child.await.unwrap());
    }).await;
    println!("outside_set={}", REQUEST.try_with(|value| *value).is_ok());
}
