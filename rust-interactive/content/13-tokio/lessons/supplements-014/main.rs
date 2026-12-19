#[tokio::main(flavor = "current_thread")]
async fn main() {
    let value = tokio::select! {
        result = async { 6 } => result,
        () = std::future::pending::<()>() => 0,
    };
    println!("selected={value}");

}
