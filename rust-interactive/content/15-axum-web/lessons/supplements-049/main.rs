use axum::{
    Router,
    body::{Body, to_bytes},
    extract::Request,
    http::Request as HttpRequest,
    middleware::{self, Next},
    response::Response,
    routing::get,
};
use tower::ServiceExt;

async fn a(req: Request, next: Next) -> Response {
    println!("a_in");
    let response = next.run(req).await;
    println!("a_out");
    response
}

async fn b(req: Request, next: Next) -> Response {
    println!("b_in");
    let response = next.run(req).await;
    println!("b_out");
    response
}

async fn report() -> &'static str {
    println!("handler");
    "ok"
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let app = Router::new()
        .route("/report", get(report))
        .layer(middleware::from_fn(a))
        .layer(middleware::from_fn(b));
    let request = HttpRequest::builder().uri("/report").body(Body::empty()).unwrap();
    let response = app.oneshot(request).await.unwrap();
    println!("status={}", response.status().as_u16());
    let body = to_bytes(response.into_body(), 1024).await.unwrap();
    println!("body={}", String::from_utf8(body.to_vec()).unwrap());
}
