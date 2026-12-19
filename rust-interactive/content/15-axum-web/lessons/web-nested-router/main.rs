use axum::{Router,body::{Body,to_bytes},extract::OriginalUri,http::{Request,StatusCode,Uri},routing::get};
use tower::ServiceExt;
async fn unknown_path() -> (StatusCode, &'static str) {
    (StatusCode::NOT_FOUND, "route missing")
}
async fn stock_missing() -> (StatusCode, &'static str) {
    (StatusCode::NOT_FOUND, "stock missing")
}

async fn stock_uri(uri: Uri, OriginalUri(original): OriginalUri) -> String {
    format!("seen={uri} original={original}")
}

#[tokio::main(flavor = "current_thread")]
async fn main(){let stock=Router::new().route("/live",get(||async{"stock ok"})).route("/inspect",get(stock_uri));
let inherited=Router::new().nest("/stock",stock.clone()).fallback(unknown_path);
let local=Router::new().nest("/stock",stock.fallback(stock_missing)).fallback(unknown_path);
for (label,router,path) in [("inherited",&inherited,"/stock/missing"),("local",&local,"/stock/live"),("local",&local,"/stock/missing"),("local",&local,"/stockroom/missing"),("local",&local,"/stock/inspect?show=1")]{let response=router.clone().oneshot(Request::get(path).body(Body::empty()).unwrap()).await.unwrap();let status=response.status().as_u16();let bytes=to_bytes(response.into_body(),128).await.unwrap();println!("{label} {path} {status} {:?}",std::str::from_utf8(&bytes).unwrap());}}
