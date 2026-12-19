use axum::{
    Router,
    body::Body,
    extract::{Path, Query},
    http::Request,
    routing::get,
};
use serde::Deserialize;
use tower::ServiceExt;

#[derive(Deserialize)]
struct Params {
    q: String,
}

async fn report(Path(name): Path<String>, Query(params): Query<Params>) -> String {
    format!("path={name} query={}", params.q)
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let app = Router::new().route("/report/{name}", get(report));
    for uri in ["/report/a+b?q=x+y", "/report/a%2Bb?q=x%2By"] {
        let req = Request::builder().uri(uri).body(Body::empty()).unwrap();
        let res = app.clone().oneshot(req).await.unwrap();
        assert_eq!(res.status().as_u16(),200);
        let body = axum::body::to_bytes(res.into_body(), 1024).await.unwrap();
        println!("{uri} -> {}", String::from_utf8(body.to_vec()).unwrap());
    }
}
