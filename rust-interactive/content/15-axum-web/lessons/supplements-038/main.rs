mod managed;
use axum::{Router,routing::get};
#[tokio::main(flavor="current_thread")]
async fn main() -> Result<(),Box<dyn std::error::Error>> {
    let listener=tokio::net::TcpListener::bind("127.0.0.1:0").await?;
    let address=listener.local_addr()?;
    let (stop,signal)=tokio::sync::oneshot::channel::<()>();
    let server=tokio::spawn(async move{axum::serve(listener,Router::new().route("/",get(||async{"ready"})))
        .with_graceful_shutdown(async{let _=signal.await;}).await});
    let result:Result<String,reqwest::Error>=async{
        let client=reqwest::Client::builder().no_proxy().timeout(std::time::Duration::from_millis(500)).build()?;
        client.get(format!("http://{address}/")).send().await?.text().await
    }.await;
    let _sent = stop.send(());
    let joined = managed::finish_server(server).await;
    let body = result?;
    joined?;
    assert_eq!(body,"ready");
    println!("服务结束");println!("已回收");Ok(())
}
