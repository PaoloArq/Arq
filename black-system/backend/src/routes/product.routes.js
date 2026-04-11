// src/routes/product.routes.js
const express = require("express");
const router = express.Router();
const controller = require("../controllers/product.controller.js");

router.get("/", controller.getProducts);
router.post("/", controller.createProduct);
router.put("/:id", controller.updateProduct);
router.delete("/:id", controller.deleteProduct);

module.exports = router;