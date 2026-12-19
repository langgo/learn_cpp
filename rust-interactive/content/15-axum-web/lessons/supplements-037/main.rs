mod managed;
use axum::{Router, routing::get};
#[tokio::main(flavor="current_thread")]
async fn main() -> Result<(), Box<dyn std::error::Error>> {
    let listener = tokio::net::TcpListener::bind("127.0.0.1:0").await?;
    let address = listener.local_addr()?;
    let app = Router::new().route("/health",get(||async{"ok"}));
    let (stop,signal) = tokio::sync::oneshot::channel();
    let server = tokio::spawn(async move {axum::serve(listener,app).with_graceful_shutdown(async{let _=signal.await;}).await});
    let result: Result<(u16,String),reqwest::Error> = async {
        let client = reqwest::Client::builder().no_proxy().timeout(std::time::Duration::from_millis(500)).build()?;
        let response = client.get(format!("http://{address}/health")).send().await?;
        let status = response.status().as_u16();
        let body = response.text().await?;
        Ok((status,body))
    }.await;
    let cleanup = managed::finish(stop,server).await;
    let (status,body) = result?;
    cleanup?;
    match status {200=>assert_eq!(body,"ok"),404=>assert!(body.is_empty()),other=>panic!("unexpected HTTP status {other}")}
    println!("status={status} body={body}");println!("server_joined");Ok(())
}
