use std::rc::Rc;
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let handle = tokio::spawn(async {
        let length = {
            let text = Rc::new(String::from("rc"));
            text.len()
        };
        tokio::task::yield_now().await;
        length
    });
    println!("length={}", handle.await.unwrap());
}
