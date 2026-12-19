use std::rc::Rc;
use tokio::task::{self, LocalSet};

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let label = Rc::new(String::from("ready"));
    let task_label = Rc::clone(&label);
    let local = LocalSet::new();
    let length = local.run_until(async move {
        let handle = task::spawn_local(async move {
            task::yield_now().await;
            task_label.len()
        });
        handle.await.unwrap()
    }).await;
    println!("label={label}; length={length}");
}
